#!/usr/bin/env python3
"""Makes the bezels of SMSPlusMetadata.zip, the metadata pack for Master System, Game Gear and SG-1000 games.

    tools/mkbezels.py fetch <cache>             download the sources
    tools/mkbezels.py make <cache> <outdir>     make the bezels and <outdir>/SMSPlusMetadata.zip
                       [--only TEXT] [--sheet DIR] [--jobs N]

Sources, kept in <cache>:
  - the metadata pack as released with v0.36, put together by Gavin Knight. The new bezels use the
    artwork of its bezels. Box art and game info are taken over unchanged. This tool therefore always
    needs that version of the pack, not a pack that already has the new bezels;
  - the names and checksums of the games from No-Intro, by way of libretro-database;
  - logos and box art from libretro-thumbnails.

What a bezel is made of:
  Master System  32 pixels of artwork left and right of the picture (256 x 192 at 32, 24)
  Game Gear      60 pixels of artwork left and right, and the screen cover of the console around the
                 picture (160 x 144 at 80, 48). The small logo at the bottom left stays visible when the
                 picture is enlarged to 240 x 216.
  SG-1000        as the Master System, always with the box art
The area above and below the picture has the blurred colours of the artwork and the logo of the game.
A game without a bezel in the old pack gets the artwork of another version of the game, or else a part
of its box art.

Files on the card, one per game file, named after its CRC32 (C is its first digit):

    /Metadata/SMS/Images/Bezels/C/CRC.444, .555    320 x 240, RGB444 for DVI and RGB555 for HSTX

A file is the width and height (uint16 each), then the pixels (uint16 each), all little endian.

tools/bezels/versions.tsv links versions of a game that have different titles, and crops.tsv gives the
part of the box art to use, without its lettering. --sheet writes PNG overviews of all bezels.

Needs Python 3 with Pillow and numpy, and the fonts Liberation and Ubuntu (Ubuntu Linux: fonts-liberation
and fonts-ubuntu). Without the font Ubuntu the name of the system is written in Liberation.
"""
import argparse
import collections
import concurrent.futures as cf
import csv
import functools
import hashlib
import json
import os
import posixpath
import re
import sys
import time
import unicodedata
import urllib.parse
import urllib.request
import zipfile

import numpy as np
from PIL import Image, ImageDraw, ImageEnhance, ImageFilter, ImageFont, ImageOps

HERE = os.path.dirname(os.path.abspath(__file__))
PACK = "https://github.com/PicoPlus-devel/pico-smsplus/releases/download/v0.36/SMSPlusMetadata.zip"
PACK_SHA256 = "3d47d3dd14b9c9306ba9484e61c938179237309d76e2a305b78056f1b5626ac3"
DAT = "https://raw.githubusercontent.com/libretro/libretro-database/master/metadat/no-intro/"
THUMBS = "libretro-thumbnails"
SYSTEMS = {"SMS": "Sega - Master System - Mark III", "GG": "Sega - Game Gear", "SG": "Sega - SG-1000"}
LABEL = {"SMS": "MASTER SYSTEM", "SG": "SG-1000"}
UA = {"User-Agent": "Mozilla/5.0 (compatible; metadata-script)"}
BEZELS = "Metadata/SMS/Images/Bezels/"
NOT_LISTED = {"FF435469": ("SG", "Choplifter")}         # in the pack, but not in No-Intro's lists
WRONG_LOGO = {"299CBB74"}                               # libretro has the logo of another game there
W, H = 320, 240
Z = 4                                                   # shapes and letters are drawn at four times the size


# ---- the sources

def get(url):
    for attempt in range(5):
        try:
            with urllib.request.urlopen(urllib.request.Request(url, headers=UA), timeout=60) as r:
                return r.read()
        except OSError as e:
            if getattr(e, "code", 0) == 404 or attempt == 4:
                raise
            time.sleep(2 + 3 * attempt)


def repo(system):
    return SYSTEMS[system].replace(" ", "_")


def picture_file(cache, system, path):
    return os.path.join(cache, "pictures", system + "_" + re.sub(r"[^A-Za-z0-9.]+", "_", path))


def fetch_picture(cache, system, path):
    """One picture of libretro-thumbnails. Some are links there: a text file with the name of another picture."""
    name = picture_file(cache, system, path)
    if os.path.exists(name):
        return None
    at = path
    try:
        for _ in range(5):
            data = get(f"https://raw.githubusercontent.com/{THUMBS}/{repo(system)}/master/" + urllib.parse.quote(at))
            if data[:4] == b"\x89PNG":
                with open(name, "wb") as f:
                    f.write(data)
                return None
            if len(data) > 300:
                break
            at = posixpath.normpath(posixpath.join(posixpath.dirname(at), data.decode().strip()))
        return path + ": not a picture"
    except OSError as e:
        return f"{path}: {e}"


def wanted(games):
    """The pictures that are used: all logos, and the box art of the games without artwork from a bezel"""
    return ({(g["sys"], g["logo"]) for g in games.values() if g["logo"]}
            | {(g["sys"], g["box"]) for g in games.values() if g["box"] and not g["art"]})


def fetch(cache):
    for d in ("dat", "pictures"):
        os.makedirs(os.path.join(cache, d), exist_ok=True)
    if not os.path.isdir(os.path.join(cache, "pack")):
        data = get(PACK)
        if hashlib.sha256(data).hexdigest() != PACK_SHA256:
            sys.exit("The metadata pack of v0.36 is not the expected file")
        name = os.path.join(cache, "pack.zip")
        with open(name, "wb") as f:
            f.write(data)
        with zipfile.ZipFile(name) as z:
            z.extractall(os.path.join(cache, "pack"))
    for name in SYSTEMS.values():
        file = os.path.join(cache, "dat", name + ".dat")
        if not os.path.exists(file):
            data = get(DAT + urllib.parse.quote(name + ".dat"))
            with open(file, "wb") as f:
                f.write(data)
    trees = os.path.join(cache, "trees.json")
    if not os.path.exists(trees):
        t = {s: [x["path"] for x in json.loads(get(
            f"https://api.github.com/repos/{THUMBS}/{repo(s)}/git/trees/master?recursive=1"))["tree"]
            if x["path"].endswith(".png")] for s in SYSTEMS}
        with open(trees, "w") as f:
            json.dump(t, f)
    games = read_games(cache)
    want = wanted(games)
    with cf.ThreadPoolExecutor(6) as ex:
        failed = [e for e in ex.map(lambda w: fetch_picture(cache, *w), sorted(want)) if e]
    print(f"{len(games)} games, {len(want)} pictures, {len(failed)} failed")
    for e in failed:
        print("  ", e)
    if failed:
        print("Run fetch again to get what is missing. A picture that is not found (404) does not exist there.")


# ---- the games: which logo, which artwork

def table(name):
    with open(os.path.join(HERE, "bezels", name), encoding="utf-8", newline="") as f:
        return [r for r in csv.reader(f, delimiter="\t", quoting=csv.QUOTE_NONE) if r and not r[0].startswith("#")]


def link_key(name):
    """The title as compared with the names of libretro's pictures"""
    n = re.sub(r"\s*[\(\[][^)\]]*[\)\]]", "", name)
    n = unicodedata.normalize("NFKD", n).encode("ascii", "ignore").decode().lower()
    m = re.match(r"(.*), (the|a)( - .*)?$", n)
    if m:
        n = m[2] + " " + m[1] + (m[3] or "")
    return re.sub(r"[^a-z0-9]", "", re.sub(r"^the ", "", n.replace("&", "and").replace("_", "and")))


def title(g):
    """The title as it is written on a bezel, with the article in front"""
    n = re.sub(r"\s*\(.*", "", g["dat"] or g["name"])
    return re.sub(r"^(.*), (The|Les|Le|La|As|Os|O|A)( - .*)?$", lambda m: m[2] + " " + m[1] + (m[3] or ""), n)


def version_key(g):
    return re.sub(r"[^a-z0-9]", "", re.sub(r"\s*\(.*", "", g["dat"] or g["name"]).lower())


def crcs(folder, ending):
    return {f[:8].upper() for _, _, fs in os.walk(folder) for f in fs if f.lower().endswith(ending)}


def read_games(cache):
    """CRC -> sys, dat (No-Intro's title), name (the pack's title), logo, box, and art: the CRC of the bezel
    in the old pack whose artwork is used, or None for the box art"""
    pack = os.path.join(cache, "pack", "Metadata", "SMS")
    listed = {}
    for s, file in SYSTEMS.items():
        with open(os.path.join(cache, "dat", file + ".dat"), encoding="utf-8") as f:
            for m in re.finditer(r'game \(\s*name "([^"]+)".*?crc ([0-9A-Fa-f]{8})', f.read(), re.S):
                listed[m[2].upper()] = (s, m[1])
    with open(os.path.join(cache, "trees.json")) as f:
        trees = json.load(f)
    index = {}
    for s, paths in trees.items():
        for d in ("Named_Boxarts", "Named_Logos"):
            exact = {os.path.basename(p)[:-4]: p for p in paths if p.startswith(d)}
            loose = collections.defaultdict(list)
            for n, p in exact.items():
                loose[link_key(n)].append(p)
            index[s, d] = exact, loose

    def find(s, d, names):
        exact, loose = index[s, d]
        for n in names:
            n = re.sub(r'[&*/:`<>?\\|"]', "_", n)
            if n in exact:
                return exact[n]
        for n in names:
            if loose.get(link_key(n)):
                region = lambda p: 0 if "Europe" in p else 1 if "USA" in p else 2 if "World" in p else 3
                return min(loose[link_key(n)], key=lambda p: (region(p), p))
        return None

    bezels = crcs(os.path.join(pack, "Images", "Bezels"), ".555")
    games = {}
    for c in sorted(crcs(os.path.join(pack, "Descr"), ".txt") | bezels):
        if c not in listed:
            continue
        s, dat = listed[c]
        name = ""
        info = os.path.join(pack, "Descr", c[0], c + ".txt")
        if os.path.exists(info):
            with open(info, "rb") as f:
                m = re.search(r"<name>([^<]*)", f.read().decode("utf-8", "replace"))
                name = m[1] if m else ""
        names = [n for n in (dat, name) if n]
        games[c] = dict(sys=s, dat=dat, name=name, bezel=c in bezels, box=find(s, "Named_Boxarts", names),
                        logo=None if c in WRONG_LOGO else find(s, "Named_Logos", names))
    linked = {r[0]: r[1] for r in table("versions.tsv")}
    for c, g in games.items():
        if g["sys"] == "SG":                            # today's strip is only 19 pixels wide
            g["art"] = None
            continue
        same = [o for o, v in games.items() if v["bezel"] and v["sys"] != "SG" and version_key(v) == version_key(g)]
        same.sort(key=lambda o: (games[o]["sys"] != g["sys"], o))
        g["art"] = c if g["bezel"] else linked.get(c) or (same[0] if same else None)
    for c, (s, name) in NOT_LISTED.items():
        g = next(v for v in games.values() if v["sys"] == s and title(v) == name)
        games[c] = dict(g, dat="", name=name, bezel=True, art=None)
    return games


# ---- drawing

@functools.lru_cache(None)
def font(names, size):
    files = {f: os.path.join(r, f) for r, _, fs in os.walk("/usr/share/fonts") for f in fs}
    for n in names:
        if n in files:
            return ImageFont.truetype(files[n], size)
    sys.exit("Font not found: " + " or ".join(names))


def clamp_size(im, k):
    return im.resize((max(1, round(im.width * k)), max(1, round(im.height * k))), Image.LANCZOS)


def word(text, size, space=0):
    """Text in white italics, for the name of the system"""
    f = font(("Ubuntu-BI.ttf", "LiberationSans-BoldItalic.ttf"), size * Z)
    im = Image.new("RGBA", (3000, size * Z * 2))
    d = ImageDraw.Draw(im)
    x = 20
    for ch in text:
        d.text((x, 10), ch, font=f, fill=(235, 235, 240) if space == 2 else (236, 236, 240))
        x += d.textlength(ch, font=f) + space * Z
    im = im.crop(im.getchannel("A").getbbox())
    return im.resize((max(1, im.width // Z), max(1, im.height // Z)), Image.LANCZOS)


def shapes(back, draw):
    im = Image.new("RGBA", (W * Z, H * Z))
    draw(ImageDraw.Draw(im))
    im = im.resize((W, H), Image.LANCZOS)
    back.paste(im, (0, 0), im)


def panel(d, left, top, right, bottom, radius):
    d.rounded_rectangle((left * Z, top * Z, right * Z, bottom * Z), radius * Z, fill=(18, 18, 21, 255),
                        outline=(74, 74, 82, 255), width=Z)


def shadow(back, box, radius, blur, strength):
    m = Image.new("L", (W, H))
    ImageDraw.Draw(m).rounded_rectangle(box, radius, fill=strength)
    back.paste((0, 0, 0), (0, 0), m.filter(ImageFilter.GaussianBlur(blur)))


def put(back, im, cx, cy, glow=None, strength=235):
    """im with its centre at cx, cy, and an edge in the colour glow"""
    layer = Image.new("RGBA", back.size)
    layer.paste(im, (cx - im.width // 2, cy - im.height // 2))
    alpha = layer.getchannel("A")
    if glow:
        g = alpha.filter(ImageFilter.MaxFilter(3)).filter(ImageFilter.GaussianBlur(1.1))
        back.paste(glow, (0, 0), g.point(lambda v: min(255, v * 2)).point(lambda v: v * strength // 255))
    back.paste(layer, (0, 0), alpha)


def blurred(art):
    im = ImageOps.fit(art, (W, H), Image.LANCZOS).filter(ImageFilter.GaussianBlur(12))
    return ImageEnhance.Brightness(ImageEnhance.Color(im).enhance(1.25)).enhance(.5)


def interest(im):
    """How much there is to see at each point: edges and colour, but not white areas"""
    a = np.asarray(im.convert("RGB"), np.float32)
    edges = np.abs(np.diff(a, axis=1)).sum(2)[1:] + np.abs(np.diff(a, axis=0)).sum(2)[:, 1:]
    colour = a.max(2) - a.min(2)
    white = ((colour < 30) & (a.min(2) > 200))[1:, 1:]
    return np.minimum(edges, 90) * (~white) + colour[1:, 1:] * .35


def strips(art, w):
    """The most interesting upright part of the left and of the right half, w x 240"""
    k = max(H / art.height, 2.2 * w / art.width)
    big = art.resize((round(art.width * k), max(H, round(art.height * k))), Image.LANCZOS)
    total = np.pad(interest(big.filter(ImageFilter.GaussianBlur(1.2))), ((1, 0), (1, 0))).cumsum(0).cumsum(1)
    out = []
    for a, b in ((0, big.width // 2 - w // 3), (big.width // 2 + w // 3, big.width)):
        a = min(a, big.width - w)
        best = None
        for y in range(0, big.height - H + 1, 3):
            for x in range(a, max(a + 1, min(b - w, big.width - w) + 1), 2):
                y1, x1 = min(y + H, total.shape[0] - 1), min(x + w, total.shape[1] - 1)
                v = total[y1, x1] - total[y, x1] - total[y1, x] + total[y, x]
                if best is None or v > best[0]:
                    best = v, x, y
        _, x, y = best
        out.append(ImageEnhance.Sharpness(big.crop((x, y, x + w, y + H))).enhance(1.35))
    return out


def columns(strip, w, right):
    """The w most interesting columns of a strip; the outer ones when it makes little difference"""
    if strip.width <= w:
        return strip.resize((w, strip.height), Image.LANCZOS)
    total = interest(strip).sum(0)
    c = np.concatenate(([0], np.cumsum(total)))
    n = strip.width - w
    outer = n if right else 0
    v = [c[min(len(total), x + w)] - c[x] - abs(x - outer) * c[-1] * .006 for x in range(n + 1)]
    x = int(np.argmax(v))
    return strip.crop((x, 0, x + w, strip.height))


class Maker:
    def __init__(self, cache):
        self.cache = cache
        self.games = read_games(cache)
        self.crops = {(r[0], r[1]): tuple(map(float, r[2:6])) for r in table("crops.tsv")}

    def old(self, c):
        """The bezel of the old pack"""
        a = np.fromfile(os.path.join(self.cache, "pack", BEZELS, c[0], c + ".555"), "<u2", offset=4).reshape(H, W)
        return Image.fromarray((np.stack([a >> 10 & 31, a >> 5 & 31, a & 31], -1) * 255 // 31).astype(np.uint8))

    def old_art(self, c):
        """Its artwork left and right of the black window, without the logos at the bottom"""
        im = self.old(c)
        if self.games[c]["sys"] == "GG":
            return im.crop((0, 0, 39, 155)), im.crop((W - 39, 0, W, 155))
        black = np.asarray(im).max(2)[H // 2] < 12
        left = right = W // 2
        while left > 0 and black[left - 1]:
            left -= 1
        while right < W - 1 and black[right + 1]:
            right += 1
        return im.crop((0, 0, min(left - 1, 46), 209)), im.crop((max(right + 2, W - 46), 0, W, 209))

    def picture(self, system, path):
        name = path and picture_file(self.cache, system, path)
        if not name or not os.path.exists(name):
            return None
        im = Image.open(name)
        return im.convert("RGBA") if im.mode == "P" and "transparency" in im.info else im

    def logo(self, c, width, height, wide=1.9):
        """The logo and its brightness. One that is not wide enough to be readable is replaced by the title."""
        g = self.games[c]
        im = self.picture(g["sys"], g["logo"])
        if im:
            im = im.convert("RGBA")
            im = im.crop(im.getchannel("A").point(lambda v: 255 if v > 24 else 0).getbbox())
            if im.width / im.height >= wide:
                im = clamp_size(im, min(width / im.width, height / im.height))
                grey, alpha = np.asarray(im.convert("L"), np.float32), np.asarray(im.getchannel("A"), np.float32)
                return im, (grey * alpha).sum() / (alpha.sum() + 1)
        im = Image.new("RGBA", (6000, 60 * Z))
        ImageDraw.Draw(im).text((20, 10), title(g).split(" - ")[0], fill=(242, 242, 246, 255),
                                font=font(("LiberationSerif-Bold.ttf",), min(17, height - 3) * Z))
        im = im.crop(im.getchannel("A").getbbox())
        return clamp_size(im, min(1 / Z, width / im.width)), 240

    def box_art(self, system, path):
        """The box art without its lettering"""
        im = self.picture(system, path).convert("RGB")
        w, h = im.size
        r = self.crops.get((system, os.path.basename(path)[:-4]))
        if not r and system == "SG":
            edge = np.asarray(im, np.float32)[int(h * .3):int(h * .7), int(w * .01):int(w * .03)].reshape(-1, 3).mean(0)
            if edge[2] > edge[0] + 35 or edge.mean() > 60:
                r = (.06, .3, .94, .86)                 # a My Card, with a blue edge
        if r:
            return im.crop((int(w * r[0]), int(h * r[1]), int(w * r[2]), int(h * r[3])))
        if system != "SG":
            sys.exit(f"tools/bezels/crops.tsv has no line for {system} {path}")
        # an SG-1000 box: the picture between two white lines, with the title in Japanese in its top fifth
        grey = np.asarray(im, np.float32).mean(2)
        lines = np.where((grey[:, int(w * .22):int(w * .8)] > 150).mean(1) > .93)[0]
        upper = [y for y in lines if h * .07 < y < h * .24]
        lower = [y for y in lines if h * .78 < y < h * .93]
        top = (max(upper) if upper else int(h * .13)) + int(h * .015)
        bottom = (min(lower) if lower else int(h * .84)) - int(h * .015)
        x = np.where((grey[top:bottom] > 38).mean(0) > .3)[0]
        x = x[x > w * .08]
        left, right = (x[0], x[-1]) if len(x) > w * .4 else (int(w * .17), int(w * .9))
        rows = np.where((grey[top:bottom, left:right] > 38).mean(1) > .25)[0]
        if len(rows) > h * .3:
            top, bottom = top + rows[0], top + rows[-1]
        return im.crop((left + 4, top + int((bottom - top) * .2), right - 4, bottom - 4))

    def screen(self, c, left, right, back):
        """Master System and SG-1000"""
        h = left.height
        m = Image.new("L", (32, h), 255)
        if h < H:                                       # the artwork fades out at the bottom
            m.paste(ImageOps.flip(Image.linear_gradient("L").resize((32, 34))), (0, h - 34))
        back.paste(left, (0, 0), m)
        back.paste(right, (W - 32, 0), m)
        shadow(back, (30, 22, 289, 217), 2, 2.5, 230)
        back.paste((0, 0, 0), (32, 24, 288, 216))
        im, light = self.logo(c, 220, 21)
        put(back, im, 160, 12, (238, 240, 246) if light < 105 else (0, 0, 0))
        put(back, word(LABEL[self.games[c]["sys"]], 8, 2), 160, 228, (0, 0, 0))
        return back

    def game_gear(self, c, left, right, back):
        for im, mirror in ((left, False), (right, True)):
            w = im.width
            n = 14 if w < 80 else 30                    # the artwork fades out towards the console
            m = Image.new("L", (w, H), 255)
            m.paste(ImageOps.invert(Image.linear_gradient("L").rotate(90).resize((n, H))), (w - n, 0))
            back.paste(im, (W - w if mirror else 0, 0), ImageOps.mirror(m) if mirror else m)
        shadow(back, (66, 37, 256, 214), 12, 4, 200)
        shapes(back, lambda d: panel(d, 68, 39, 252, 211, 10))
        shapes(back, lambda d: [panel(d, x, 213, x + 37, 237, 4) for x in (1, 282)])
        im, light = self.logo(c, 35, 20, 0)
        put(back, im, 20, 225, (238, 240, 246) if light < 95 else None, 200)
        put(back, word("GAME", 7), 301, 221)
        put(back, word("GEAR", 7), 301, 230)
        im, light = self.logo(c, 190, 24, 1.2)
        put(back, im, 160, 25, (238, 240, 246) if light < 95 else (0, 0, 0))
        name = word("GAME GEAR", 9, 1)
        put(back, name, 166, 201)
        x = 160 - name.width // 2 - 13
        shapes(back, lambda d: [d.polygon([((x + i * 5 + a) * Z, y * Z) for a, y in ((3, 196), (6, 196), (2, 205), (-1, 205))],
               fill=q) for i, q in enumerate(((220, 45, 50, 255), (45, 170, 80, 255), (55, 95, 215, 255)))])
        return back

    def make(self, c):
        g = self.games[c]
        s, art = g["sys"], g["art"]
        if art:
            left, right = self.old_art(art)
            both = Image.new("RGB", (left.width + right.width, left.height))
            both.paste(left, (0, 0))
            both.paste(right, (left.width, 0))
            back = blurred(both)
            source = self.games[art]["sys"]
            if s == "SMS":
                if source == "GG":
                    left, right = (x.resize((round(x.width * 209 / 155), 209), Image.LANCZOS) for x in (left, right))
                return self.screen(c, columns(left, 32, False), columns(right, 32, True), back)
            wide = [im.resize((60 if source == "GG" else round(im.width * H / im.height), H), Image.LANCZOS)
                    for im in (left, right)]
            return self.game_gear(c, *(ImageEnhance.Sharpness(im).enhance(1.4) for im in wide), back)
        if s != "SG":
            im = self.box_art(s, g["box"])
            back = blurred(im)
            return self.screen(c, *strips(im, 32), back) if s == "SMS" else self.game_gear(c, *strips(im, 88), back)
        same = [g] + [v for v in self.games.values() if v["sys"] == "SG" and link_key(title(v)) == link_key(title(g))]
        box = next((v["box"] for v in same if v["box"]), None)
        if box and self.picture("SG", box):
            im = self.box_art("SG", box)
            return self.screen(c, *strips(im, 32), blurred(im))
        # no box art: the strip of the old bezel, enlarged, and mirrored on the right
        im = self.old(c).crop((0, 18, 19, H))
        im = im.resize((32, round(im.height * 32 / 19)), Image.LANCZOS)
        rows = interest(im).sum(1)
        total = np.concatenate(([0], np.cumsum(rows)))
        y = int(np.argmax([total[min(len(rows), t + H)] - total[t] for t in range(im.height - H + 1)]))
        im = im.crop((0, y, 32, y + H))
        return self.screen(c, im, ImageOps.mirror(im), blurred(im))


def encode(im, bits):
    """RGB444 or RGB555 with the header, dithered so that a smooth change of colour shows no bands"""
    a = np.asarray(im.convert("RGB"), dtype=np.float32) * (((1 << bits) - 1) / 255)
    t = (np.array([[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]], dtype=np.float32) + 0.5) / 16
    a = a + np.tile(t, (H // 4, W // 4))[:, :, None]
    a = np.minimum(a.astype(np.uint16), (1 << bits) - 1)
    v = a[..., 0] << (2 * bits) | a[..., 1] << bits | a[..., 2]
    return np.array([W, H], "<u2").tobytes() + v.astype("<u2").tobytes()


# ---- the pack

MAKER = None


def start(cache):
    global MAKER
    MAKER = Maker(cache)


def job(task):
    group, outdir, thumb = task
    im = MAKER.make(group[0])
    for bits, ending in ((5, ".555"), (4, ".444")):
        data = encode(im, bits)
        for c in group:
            folder = os.path.join(outdir, BEZELS, c[0])
            os.makedirs(folder, exist_ok=True)
            with open(os.path.join(folder, c + ending), "wb") as f:
                f.write(data)
    return group, im.resize((180, 135), Image.LANCZOS) if thumb else None


def make(cache, outdir, only, sheet, jobs):
    start(cache)
    games = MAKER.games
    groups = collections.defaultdict(list)              # files that get the same bezel
    for c, g in games.items():
        if only and only.lower() not in title(g).lower():
            continue
        of = g["art"] or (c if g["bezel"] else None)
        art = hashlib.md5(MAKER.old(of).tobytes()).hexdigest() if of else g["box"]
        groups[g["sys"], art, g["logo"] or title(g), g["box"] if g["sys"] == "SG" else ""].append(c)
    with cf.ProcessPoolExecutor(jobs, initializer=start, initargs=(cache,)) as ex:
        done = list(ex.map(job, [(g, outdir, bool(sheet)) for g in groups.values()], chunksize=4))
    print(f"{len(done)} bezels for {sum(len(g) for g, _ in done)} files")
    for s, path in sorted(wanted(games)):
        if not os.path.exists(picture_file(cache, s, path)):
            print(f"   not in the cache: {s} {path}")
    if sheet:
        os.makedirs(sheet, exist_ok=True)
        for s in SYSTEMS:
            part = sorted(((title(games[g[0]]), g[0], im) for g, im in done if games[g[0]]["sys"] == s), key=lambda x: x[:2])
            for n in range(0, len(part), 110):
                page = Image.new("RGB", (11 * 182, 10 * 152), (70, 72, 80))
                d = ImageDraw.Draw(page)
                for i, (name, c, im) in enumerate(part[n:n + 110]):
                    x, y = i % 11 * 182 + 1, i // 11 * 152 + 1
                    page.paste(im, (x, y))
                    d.text((x, y + 136), c + " " + name[:20], fill=(255, 255, 255))
                page.save(os.path.join(sheet, f"{s}-{n // 110 + 1}.png"))
    if only:
        return
    pack = os.path.join(cache, "pack")
    walk = lambda root: {os.path.relpath(os.path.join(r, f), root) for r, _, fs in os.walk(root) for f in fs}
    new = {f for f in walk(outdir) if f.startswith(BEZELS)}
    kept = {f for f in walk(pack) if not f.startswith(BEZELS)}
    name = os.path.join(outdir, "SMSPlusMetadata.zip")
    with zipfile.ZipFile(name, "w", zipfile.ZIP_DEFLATED, compresslevel=6) as z:
        for f in sorted(kept | new):
            z.write(os.path.join(outdir if f in new else pack, f), f)
    print(f"{name}: {len(kept) + len(new)} files, {os.path.getsize(name)} bytes")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="command", required=True)
    f = sub.add_parser("fetch")
    f.add_argument("cache")
    m = sub.add_parser("make")
    m.add_argument("cache")
    m.add_argument("outdir")
    m.add_argument("--only", metavar="TEXT", help="only games with TEXT in the title; makes no zip")
    m.add_argument("--sheet", metavar="DIR", help="write PNG overviews")
    m.add_argument("--jobs", type=int, default=os.cpu_count())
    a = p.parse_args()
    if a.command == "fetch":
        fetch(a.cache)
    else:
        make(a.cache, a.outdir, a.only, a.sheet, a.jobs)


if __name__ == "__main__":
    main()
