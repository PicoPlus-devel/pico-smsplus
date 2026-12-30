/**
 * Copyright (c) 2020 Raspberry Pi (Trading) Ltd.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/divider.h"
#include "hardware/clocks.h"
#include "hardware/vreg.h"
#include "hardware/watchdog.h"
#include "util/work_meter.h"
#include "ff.h"
#include "tusb.h"
#include "gamepad.h"
#include "gpio_gamepad.h"
#include "menu.h"
#include "nespad.h"
#include "wiipad.h"
#include "FrensHelpers.h"
// pico-bootLoader attract mode may start this application with a random game from here
// (bootloader builds only, see pico_shared/attract.h).
FRENS_ATTRACT_DIRS("/roms/SMS");
#include "settings.h"
#include "FrensFonts.h"
#include "vumeter.h"
#include "shared.h"
#include "mytypes.h"
#include "menu_settings.h"
#include "state.h"

bool isFatalError = false;
static FATFS fs;
char *romName;
bool showSettings = false;
bool loadSaveStateMenu = false;
SaveStateTypes quickSaveAction = SaveStateTypes::NONE;
static int cartType = TYPE_SMS; // TYPE_SMS, TYPE_GG or TYPE_SG
static uint32_t start_tick_us = 0;
static uint32_t fps = 0;
static uint8_t framesbeforeAutoStateIsLoaded = 0;
static char fpsString[3] = "00";
#if PICO_RP2350
extern const unsigned char EmuOverlay_444[];
extern const unsigned char EmuOverlay_555[];
#if HSTX && HSTX_ZOOM
#include "side_bezel.h"
extern "C" const side_bezel_t SideBezelGG;
#endif
#endif
// DVI Note: When using framebuffer or render audio per frame, AUDIOBUFFERSIZE must be increased to 1024
// #if PICO_RP2350
// #define AUDIOBUFFERSIZE 1024
// #else
// #define AUDIOBUFFERSIZE 512
// #endif
#define AUDIOBUFFERSIZE 1024

#define EMULATOR_CLOCKFREQ_KHZ 252000 //  Overclock frequency in kHz when using Emulator
static uint32_t CPUFreqKHz = EMULATOR_CLOCKFREQ_KHZ;
// Visibility configuration for options menu
// 1 = show option line, 0 = hide, -1 = always hidden.
// Designated initializers, like g_settings_descriptions in menu_settings.h, so
// each value stays bound to its enum tag; options not listed are hidden (0).
const int8_t g_settings_visibility_sms[MOPT_COUNT] = {
    [MOPT_EXIT_GAME]                 = 0,  // Always visible when in-game.
    [MOPT_RESET_GAME]                = 0,  // Always visible when in-game.
    [MOPT_REBOOT_TO_LOADER]          = BOOTLOADER_BUILD, // Only when built for the loader
    [MOPT_SAVE_RESTORE_STATE]        = 0,  // Always visible when in-game.
    [MOPT_SCREENMODE]                = 1,
    [MOPT_SCANLINES]                 = 0,  // Superseded by Screen Mode
    [MOPT_SCANLINE_TYPE]             = HSTX,
    [MOPT_FPS_OVERLAY]               = 1,
    [MOPT_AUDIO_ENABLE]              = 0,
    [MOPT_FRAMESKIP]                 = 0,
    [MOPT_DISPLAY_MODE]              = HSTX && ENABLEDVI, // non-HSTX builds always use HDMI
    [MOPT_EXTERNAL_AUDIO]            = (EXT_AUDIO_IS_ENABLED),
    [MOPT_FONT_COLOR]                = 1,
    [MOPT_FONT_BACK_COLOR]           = 1,
    [MOPT_FRUITJAM_VUMETER]          = ENABLE_VU_METER,
    [MOPT_VOLUME_CONTROL]            = FRENS_VOLUME_CONTROL,
    [MOPT_DMG_PALETTE]               = 0,  // Game Boy only
    [MOPT_BORDER_MODE]               = 0,  // Game Boy only
    [MOPT_RAPID_FIRE_ON_A]           = 0,
    [MOPT_RAPID_FIRE_ON_B]           = 0,
    [MOPT_AUTO_INSERT_FDS_DISK_A]    = 0,  // FDS (NES) only
    [MOPT_AUTO_SWAP_FDS_DISK]        = 0,  // FDS (NES) only
    [MOPT_FDS_DISK_SWAP]             = 0,  // FDS (NES) only
    [MOPT_OVERCLOCK]                 = 0,
    [MOPT_FM_AUDIO]                  = HSTX, // YM2413 FM, RP2350 with HSTX only
    [MOPT_ENTER_BOOTSEL_MODE]        = 1,
    [MOPT_CONTROLLER_TEST]           = 1,
    [MOPT_RECENT_GAMES]              = 1,  // Rom browser only; menu.cpp gates in-game
    [MOPT_USB_DRIVE_MODE]            = 0,  // USB drive mode (menu.cpp force-shows this in the rom browser)
    [MOPT_CASSETTE]                  = 0,  // TI-99/4A only
    [MOPT_DISK]                      = 0,  // TI-99/4A only
    [MOPT_SERIAL_KEYBOARD]           = 0,  // TI-99/4A only
    [MOPT_SPRITE_LIMIT]              = 0,  // NES only
    [MOPT_MENU_OVERSCAN]             = 0,  // Overscan in menu (menu.cpp force-shows this below the menu colors)
    [MOPT_GENESIS_PAD]               = 0,  // Genesis only
    [MOPT_NES_PALETTE]               = 0,  // NES only
    [MOPT_BUTTON_LAYOUT]             = 1,  // NES or SNES: buttons 1 and 2 on NES B and A, or a SNES pad's Y and B
};
const uint8_t g_available_screen_modes_sms[] = {
#if PICO_RP2350
    0, // SCANLINE_8_7, Does not work well with borders
#else
    1, // SCANLINE_8_7,
#endif
#if PICO_RP2350
    0, // NOSCANLINE_8_7, Does not work well with borders
#else
    1, // NOSCANLINE_8_7,
#endif
    1, // SCANLINE_1_1,
    1  // NOSCANLINE_1_1
};

#define fpsfgcolor 0;     // black
#define fpsbgcolor 0xFFF; // white

#define MARGINTOP 24
#define MARGINBOTTOM 4

#define FPSSTART (((MARGINTOP + 7) / 8) * 8)
#define FPSEND ((FPSSTART) + 8)
#define FPSLEFTMARGIN 40
#define PICTURE_X 32 // sms_render_line() puts a line at this column, a Game Gear line 48 further

#if PICO_RP2350
#define COUNT_OF(a) ((int)(sizeof(a) / sizeof((a)[0])))
// ---------------------------------------------------------------------------
// The emulator's own rows of the settings menu (menuSetEmulatorOptions), kept in
// a file of their own as "name=value" lines, so the shared settings file stays
// as it is. All boards keep all values: a board without the picture sizes
// (PicoDVI) leaves those of another board on the card alone.
// ---------------------------------------------------------------------------
#define SMS_SETTINGS_FILE "/settings_SMSx.dat"
#define GG_ZOOM_COUNT 3
#define SMS_ZOOM_COUNT 2
// Without a file, and what DEFAULT in the settings menu selects: Normal on HDMI, Fit on the
// Touch Deck's small LCD (FRENS_LCD), where only Fit gives the picture the whole screen height.
#if FRENS_LCD
#define GG_ZOOM_DEFAULT 2  // Fit
#define SMS_ZOOM_DEFAULT 1 // Fit
#else
#define GG_ZOOM_DEFAULT 0  // Normal
#define SMS_ZOOM_DEFAULT 0 // Normal
#endif
// indexes into the tables of names, and what the file holds
static int ggZoom = GG_ZOOM_DEFAULT, smsZoom = SMS_ZOOM_DEFAULT;
static int ggZoomSaved = GG_ZOOM_DEFAULT, smsZoomSaved = SMS_ZOOM_DEFAULT;
// Around the picture: the bezel of the game from the metadata pack (a Game Gear game without one
// gets the console), for a Game Gear game always the drawing of the console, or nothing
enum { GG_BEZEL_THEMED, GG_BEZEL_CONSOLE, GG_BEZEL_OFF };
static const char *const ggBezelNames[] = {"Game-Specific", "Game Gear Console", "Off"};
static int ggBezel = GG_BEZEL_THEMED, ggBezelSaved = GG_BEZEL_THEMED;

static void sms_settings_save()
{
    if (ggZoom == ggZoomSaved && smsZoom == smsZoomSaved && ggBezel == ggBezelSaved)
    {
        return;
    }
    char text[48];
    int n = snprintf(text, sizeof(text), "gg_zoom=%d\nsms_zoom=%d\ngg_bezel=%d\n", ggZoom, smsZoom, ggBezel);
    FIL *fil = (FIL *)Frens::f_malloc(sizeof(FIL)); // too large for the stack, below the menu
    UINT bw;
    if (f_open(fil, SMS_SETTINGS_FILE, FA_WRITE | FA_CREATE_ALWAYS) == FR_OK)
    {
        if (f_write(fil, text, n, &bw) == FR_OK && bw == (UINT)n)
        {
            ggZoomSaved = ggZoom;
            smsZoomSaved = smsZoom;
            ggBezelSaved = ggBezel;
        }
        f_close(fil);
    }
    Frens::f_free(fil);
}

// "key=<digit>" at the start of line, below `count`: the digit, else -1
static int settingDigit(const char *line, const char *key, int count)
{
    const size_t k = strlen(key);
    if (strncmp(line, key, k) != 0 || line[k] < '0' || line[k] >= '0' + count)
    {
        return -1;
    }
    return (line[k + 1] == 0 || line[k + 1] == '\r' || line[k + 1] == '\n') ? line[k] - '0' : -1;
}

static void sms_settings_load()
{
    FIL *fil = (FIL *)Frens::f_malloc(sizeof(FIL));
    char text[128];
    UINT n = 0;
    if (f_open(fil, SMS_SETTINGS_FILE, FA_READ) != FR_OK)
    {
        Frens::f_free(fil);
        return;
    }
    f_read(fil, text, sizeof(text) - 1, &n);
    f_close(fil);
    Frens::f_free(fil);
    text[n] = 0;
    // By hand rather than with sscanf, which would pull in newlib's scanf and
    // locale: about 20 KB of flash and 364 bytes of SRAM for three digits.
    for (char *line = text; *line;)
    {
        int v;
        if ((v = settingDigit(line, "gg_zoom=", GG_ZOOM_COUNT)) >= 0)
        {
            ggZoom = v;
        }
        else if ((v = settingDigit(line, "sms_zoom=", SMS_ZOOM_COUNT)) >= 0)
        {
            smsZoom = v;
        }
        else if ((v = settingDigit(line, "gg_bezel=", COUNT_OF(ggBezelNames))) >= 0)
        {
            ggBezel = v;
        }
        line += strcspn(line, "\n"); // to the next line
        if (*line)
        {
            line++;
        }
    }
    ggZoomSaved = ggZoom;
    smsZoomSaved = smsZoom;
    ggBezelSaved = ggBezel;
}

static int opt_gg_bezel_get(void)
{
    return ggBezel;
}

// SAVE in the settings menu. loadoverlay() picks it up when the menu closes.
static void opt_gg_bezel_set(int choice)
{
    ggBezel = choice;
    sms_settings_save();
}
#endif // PICO_RP2350

#if HSTX && HSTX_ZOOM
// ---------------------------------------------------------------------------
// Picture size (HSTX boards, and the LCD of HW_CONFIG 19).
//
// The HSTX scan-out magnifies the picture where it already is in the
// framebuffer (hstx_setZoom, pico_shared/drivers/pico_hdmi/hstx_zoom.h), so no
// buffer is added and the drawing code stays as it is. The LCD back-end shows
// the same window at half these sizes, without the bezel around it.
//   Game Gear, 160x144:     Normal, 3x (480x432, every pixel on 3x3, with the
//                           bezel around it) or Fit (534x480, the full height)
//   Master System, SG-1000: Normal or Fit (256x192 at 2.5x: the whole screen;
//                           a 224-line picture at 15/7, 548x480)
// The zoom is off while a menu is shown, as the menus draw at the normal layout.
//
// Two rows of the settings menu (menuSetEmulatorOptions) and SELECT + Button1 /
// Button2 change it; the hotkeys change the size of the system that is running.
// Like the other hotkeys, SELECT + Button1/2 do not write to the card at once:
// the sizes are saved when the settings menu opens and when the game ends.
// ---------------------------------------------------------------------------
static const char *const ggZoomNames[] = {"Normal", "3x", "Fit"};
static const int ggZoomModes[] = {HSTX_ZOOM_OFF, HSTX_ZOOM_3X, HSTX_ZOOM_10_3};
static const char *const smsZoomNames[] = {"Normal", "Fit"};
static const int smsZoomModes[] = {HSTX_ZOOM_OFF, HSTX_ZOOM_5_2};
static_assert(COUNT_OF(ggZoomModes) == GG_ZOOM_COUNT && COUNT_OF(smsZoomModes) == SMS_ZOOM_COUNT);
static bool zoomOn = false;                   // the game is shown, not a menu
static bool zoom224 = false;                  // the window set for the 224-line mode
// With a Game Gear picture magnified the frame rate moves into the bezel left
// of it (Fit leaves columns 0..25 of the framebuffer visible). A Master System
// picture fills the screen when magnified, so there it stays in the picture.
#define FPSLEFTMARGIN_ZOOMED 8
static int fpsLeftMargin = FPSLEFTMARGIN;
// The LCD (FRENS_LCD) gets the bezel beside it once, not with every frame, so there a magnified
// Game Gear picture gets the frame rate in its top left corner.
static int fpsTop = FPSSTART;

// The picture of the running game magnified as chosen (on), or at the normal
// layout (off: a menu). A Master System game in the 224-line mode has all 224
// lines from row 8 (render_full_224, render.c); Fit shows them at 15/7 instead
// of 2.5x, 548x480, so none is cut off.
static void applyZoom(bool on)
{
    const bool gg = cartType == TYPE_GG;
    const char *name = gg ? ggZoomNames[ggZoom] : smsZoomNames[smsZoom];
    int mode = !on ? HSTX_ZOOM_OFF : gg ? ggZoomModes[ggZoom] : smsZoomModes[smsZoom];
    zoom224 = !gg && IS_224_MODE;
    if (zoom224 && mode != HSTX_ZOOM_OFF)
    {
        mode = HSTX_ZOOM_15_7;
    }
    const bool fits = gg        ? hstx_setZoom(mode, PICTURE_X + 48, MARGINTOP + 24, 160, 144)
                      : zoom224 ? hstx_setZoom(mode, PICTURE_X, MARGINTOP - 16, 256, 224)
                                : hstx_setZoom(mode, PICTURE_X, MARGINTOP, 256, 192);
    if (!fits)
    {
        printf("%s size %s does not fit, shown as Normal\n", gg ? "Game Gear" : "Master System", name);
        mode = HSTX_ZOOM_OFF;
    }
    else if (on)
    {
        printf("%s size: %s%s\n", gg ? "Game Gear" : "Master System", name, zoom224 ? " (224 lines)" : "");
    }
    else
    {
        printf("Picture size: Normal for the menu (%s kept)\n", name);
    }
    zoomOn = on;
#if FRENS_LCD
    const bool fpsInPicture = gg && mode != HSTX_ZOOM_OFF;
    fpsTop = fpsInPicture ? MARGINTOP + 24 : FPSSTART;
    fpsLeftMargin = fpsInPicture ? PICTURE_X + 48 + 8 : FPSLEFTMARGIN;
#else
    fpsLeftMargin = gg && mode != HSTX_ZOOM_OFF ? FPSLEFTMARGIN_ZOOMED : FPSLEFTMARGIN;
#endif
}

static int opt_gg_zoom_get(void)
{
    return ggZoom;
}

// SAVE in the settings menu. A running game picks it up when the menu closes.
static void opt_gg_zoom_set(int choice)
{
    ggZoom = choice;
    sms_settings_save();
}

static int opt_sms_zoom_get(void)
{
    return smsZoom;
}

static void opt_sms_zoom_set(int choice)
{
    smsZoom = choice;
    sms_settings_save();
}

#else
static constexpr int fpsLeftMargin = FPSLEFTMARGIN;
static constexpr int fpsTop = FPSSTART;
#endif

#if PICO_RP2350
static const MenuEmulatorOption smsOptions[] = {
#if HSTX && HSTX_ZOOM
    {"Game Gear size", "Normal, 3x or Fit (Select+B1/B2)", COUNT_OF(ggZoomModes), ggZoomNames, GG_ZOOM_DEFAULT,
     opt_gg_zoom_get, opt_gg_zoom_set},
    {"Master System size", "Normal or Fit, also SG-1000 (Select+B1)", COUNT_OF(smsZoomModes), smsZoomNames,
     SMS_ZOOM_DEFAULT, opt_sms_zoom_get, opt_sms_zoom_set},
#endif
    {"Border", "Console is for Game Gear games only", COUNT_OF(ggBezelNames), ggBezelNames,
     GG_BEZEL_THEMED, opt_gg_bezel_get, opt_gg_bezel_set},
};
#endif

static bool reset = false;
static bool resetGame = false;
#if PICO_RP2350
static bool shown224 = false; // the last frame was a whole 224-line picture (render_full_224)
#endif

#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
// Cached Wii pad state updated once per frame in ProcessAfterFrameIsRendered()
static uint16_t wiipad_raw_cached = 0;
#endif

// The Sega Master system color palette converted to RGB444
// so it can be used with the DVI library.
// from https://segaretro.org/Palette
#if 0
#if !HSTX
// RGB444 format
WORD SMSPaletteRGB[64] = {
    0x0, 0x500, 0xA00, 0xF00, 0x50, 0x550, 0xA50, 0xF50,
    0xA0, 0x5A0, 0xAA0, 0xFA0, 0xF0, 0x5F0, 0xAF0, 0xFF0,
    0x5, 0x505, 0xA05, 0xF05, 0x55, 0x555, 0xA55, 0xF55,
    0xA5, 0x5A5, 0xAA5, 0xFA5, 0xF5, 0x5F5, 0xAF5, 0xFF5,
    0xA, 0x50A, 0xA0A, 0xF0A, 0x5A, 0x55A, 0xA5A, 0xF5A,
    0xAA, 0x5AA, 0xAAA, 0xFAA, 0xFA, 0x5FA, 0xAFA, 0xFFA,
    0xF, 0x50F, 0xA0F, 0xF0F, 0x5F, 0x55F, 0xA5F, 0xF5F,
    0xAF, 0x5AF, 0xAAF, 0xFAF, 0xFF, 0x5FF, 0xAFF, 0xFFF};
#else
// RGB555 format
WORD SMSPaletteRGB[64] = {
    0x0, 0x500, 0xA00, 0xF00, 0x50, 0x550, 0xA50, 0xF50,
    0xA0, 0x5A0, 0xAA0, 0xFA0, 0xF0, 0x5F0, 0xAF0, 0xFF0,
    0x5, 0x505, 0xA05, 0xF05, 0x55, 0x555, 0xA55, 0xF55,
    0xA5, 0x5A5, 0xAA5, 0xFA5, 0xF5, 0x5F5, 0xAF5, 0xFF5,
    0xA, 0x50A, 0xA0A, 0xF0A, 0x5A, 0x55A, 0xA5A, 0xF5A,
    0xAA, 0x5AA, 0xAAA, 0xFAA, 0xFA, 0x5FA, 0xAFA, 0xFFA,
    0xF, 0x50F, 0xA0F, 0xF0F, 0x5F, 0x55F, 0xA5F, 0xF5F,
    0xAF, 0x5AF, 0xAAF, 0xFAF, 0xFF, 0x5FF, 0xAFF, 0xFFF};
#endif // HSTX
#endif

/* One-pole DC-blocker (R = 1 - 1/512, ~14 Hz cutoff). PSG-only output is
   unsigned 0..0x7FFF; PSG+FM mix is signed int16. Sign-extend raw_l/r
   directly — an unsigned cast wraps negative FM peaks to large positives
   and corrupts the filter state with spurious step inputs. The clamp at
   the end catches the rare PSG+FM peaks that exceed int16. */
static inline void psg_postprocess(short raw_l, short raw_r,
                                   short *out_l, short *out_r)
{
    static int32_t prev_l = 0, prev_r = 0;
    static int32_t dc_l   = 0, dc_r   = 0;
    int32_t xl = (int32_t)raw_l;
    int32_t xr = (int32_t)raw_r;
    int32_t yl = xl - prev_l + dc_l - (dc_l >> 9);
    int32_t yr = xr - prev_r + dc_r - (dc_r >> 9);
    prev_l = xl; prev_r = xr;
    dc_l   = yl; dc_r   = yr;
    /* +3.5 dB makeup gain (×1.5). PSG-only peaks land near -2.5 dBFS,
       FM-mixed peaks near -3.5 dBFS — comfortable below the int16 ceiling
       so the clamp rarely fires in practice. */
    yl = yl + (yl >> 1);
    yr = yr + (yr >> 1);
    if (yl > 32767) yl = 32767; else if (yl < -32768) yl = -32768;
    if (yr > 32767) yr = 32767; else if (yr < -32768) yr = -32768;
    *out_l = (short)yl;
    *out_r = (short)yr;
}

// A frame of sound to the display: HDMI, or the PicoDVI ring (the rest of the frame is dropped
// when that is full).
static void inline processaudioPerFrameDisplay()
{
    int i = 0;
    const int made = snd.bufsize;
    const int count = Frens::soundFrameSamples(made, false);
    Frens::Video::audioWrite(count, [&](int &l, int &r) __attribute__((always_inline))
    {
        const int from = i++ * made / count;
        short ol, or_;
        psg_postprocess(snd.buffer[0][from], snd.buffer[1][from], &ol, &or_);
        l = ol;
        r = or_;
#if ENABLE_VU_METER
        if (!FRENS_VIDEO_PICODVI && settings.flags.enableVUMeter) // as before: HDMI only
        {
            addSampleToVUMeter(ol);
        }
#endif
    });
}
static void inline processaudioPerFrameI2S()
{
    const int made = snd.bufsize;
    const int count = Frens::soundFrameSamples(made, true);
    for (int i = 0; i < count; i++)
    {
        const int from = i * made / count;
        short l = snd.buffer[0][from];
        short r = snd.buffer[1][from];
        short ol, or_;
        psg_postprocess(l, r, &ol, &or_);
        /* I2S DAC feeds an amp/headphone directly with no downstream volume
           control, and the SMS+FM mix peaks much hotter than the NES mixer
           pico_shared was tuned for — cut -6 dB here. */
        ol = (short)(ol >> 1);
        or_ = (short)(or_ >> 1);
        EXT_AUDIO_ENQUEUE_SAMPLE(ol, or_);
#if ENABLE_VU_METER
        if (settings.flags.enableVUMeter)
        {
            addSampleToVUMeter(ol);
        }
#endif
    }
}
// Don't process audio per line, but per frame
#if 0
int sampleIndex = 0;
void in_ram(processaudio)(int offset)
{
    int samples = 4; // 735/192 = 3.828125 192*4=768 735/3=245
    if (offset == (IS_GG ? 24 : 0))
    {
        sampleIndex = 0;
    }
    else
    {
        sampleIndex += samples;
        if (sampleIndex >= 735)
        {
            return;
        }
    }
    short *p1 = snd.buffer[0] + sampleIndex;
    short *p2 = snd.buffer[1] + sampleIndex;
#if !HSTX
    while (samples)
    {
        auto &ring = dvi_->getAudioRingBuffer();
        auto n = std::min<int>(samples, ring.getWritableSize());
        if (!n)
        {
            return;
        }
        auto p = ring.getWritePointer();
        int ct = n;
        while (ct--)
        {
            int l = *p1++; // (*p1++ << 16) + *p2++;
            // works also : int l = (*p1++ + *p2++) / 2;
            int r = *p2++;
            // int l = *wave1++;
#if EXT_AUDIO_IS_ENABLED
            if (settings.flags.useExtAudio)
            {
                // uint32_t sample32 = (l << 16) | (r & 0xFFFF);
                EXT_AUDIO_ENQUEUE_SAMPLE(l, r);
            }
            else
            {
                *p++ = {static_cast<short>(l), static_cast<short>(r)};
            }
#else
            *p++ = {static_cast<short>(l), static_cast<short>(r)};
#endif
        }
#if EXT_AUDIO_IS_ENABLED
        if (!settings.flags.useExtAudio)
        {
            ring.advanceWritePointer(n);
        }
#else
        ring.advanceWritePointer(n);
#endif
        samples -= n;
    }
#else
    for (int i = 0; i < samples; i++)
    {
        int l = *p1++; // (*p1++ << 16) + *p2++;
        // works also : int l = (*p1++ + *p2++) / 2;
        int r = *p2++;
        // int l = *wave1++;
        // int r = l;
        EXT_AUDIO_ENQUEUE_SAMPLE(l, r);
#if ENABLE_VU_METER
        if (settings.flags.enableVUMeter)
        {
            addSampleToVUMeter(l);
        }
#endif
    }
#endif
}
#endif

extern "C" void in_ram(sms_palette_syncGG)(int index)
{
    // The GG has a different palette format
    int r = ((vdp.cram[(index << 1) | 0] >> 1) & 7) << 5;
    int g = ((vdp.cram[(index << 1) | 0] >> 5) & 7) << 5;
    int b = ((vdp.cram[(index << 1) | 1] >> 1) & 7) << 5;
#if !HSTX
    int r444 = ((r << 4) + 127) >> 8; // equivalent to (r888 * 15 + 127) / 255
    int g444 = ((g << 4) + 127) >> 8; // equivalent to (g888 * 15 + 127) / 255
    int b444 = ((b << 4) + 127) >> 8;
    palette444[index] = (r444 << 8) | (g444 << 4) | b444;
#else
    int r555 = ((r << 5) + 127) >> 8; // equivalent to (r888 * 31 + 127) / 255
    int g555 = ((g << 5) + 127) >> 8; // equivalent to (g888 * 31 + 127) / 255
    int b555 = ((b << 5) + 127) >> 8;

    palette444[index] = (r555 << 10) | (g555 << 5) | b555;
#endif
    return;
}

extern "C" void in_ram(sms_palette_sync)(int index)
{
#if 0
    // Get SMS palette color index from CRAM
    WORD r = ((vdp.cram[index] >> 0) & 3);
    WORD g = ((vdp.cram[index] >> 2) & 3);
    WORD b = ((vdp.cram[index] >> 4) & 3);
    WORD tableIndex = b << 4 | g << 2 | r;
    // Get the RGB444 color from the SMS RGB444 palette
    palette444[index] = SMSPaletteRGB[tableIndex];
#endif
#if 1
    // Alternative color rendering below
    WORD r = ((vdp.cram[index] >> 0) & 3) << 6;
    WORD g = ((vdp.cram[index] >> 2) & 3) << 6;
    WORD b = ((vdp.cram[index] >> 4) & 3) << 6;

#if !HSTX
    int r444 = ((r << 4) + 127) >> 8; // equivalent to (r888 * 15 + 127) / 255
    int g444 = ((g << 4) + 127) >> 8; // equivalent to (g888 * 15 + 127) / 255
    int b444 = ((b << 4) + 127) >> 8;
    palette444[index] = (r444 << 8) | (g444 << 4) | b444;
#else
    int r555 = ((r << 5) + 127) >> 8; // equivalent to (r888 * 31 + 127) / 255
    int g555 = ((g << 5) + 127) >> 8; // equivalent to (g888 * 31 + 127) / 255
    int b555 = ((b << 5) + 127) >> 8;
    palette444[index] = (r555 << 10) | (g555 << 5) | b555;
#endif
#endif
    return;
}

// SG-1000: fixed TMS9918A palette, set once at reset.
// The TMS palette uses channel values up to 255, so scale by 15 (31) rather than
// 16 (32): the conversion used for SMS/GG above overflows for values >= 249
// (>= 253 for 555) and would turn white into near black.
extern "C" void sms_palette_syncSG(int index)
{
    const uint8 *rgb = tms_palette_rgb[index & 15];
    int r = rgb[0];
    int g = rgb[1];
    int b = rgb[2];
#if !HSTX
    int r444 = ((r << 4) - r + 127) >> 8; // (r888 * 15 + 127) / 256, max 15
    int g444 = ((g << 4) - g + 127) >> 8;
    int b444 = ((b << 4) - b + 127) >> 8;
    palette444[index] = (r444 << 8) | (g444 << 4) | b444;
#else
    int r555 = ((r << 5) - r + 127) >> 8; // (r888 * 31 + 127) / 256, max 31
    int g555 = ((g << 5) - g + 127) >> 8;
    int b555 = ((b << 5) - b + 127) >> 8;
    palette444[index] = (r555 << 10) | (g555 << 5) | b555;
#endif
}

extern "C" void in_ram(sms_render_line)(int line, const uint8_t *buffer)
{
    // DVI top margin has #MARGINTOP lines
    // DVI bottom margin has #MARGINBOTTOM lines
    // DVI usable screen estate: MARGINTOP .. (240 - #MARGINBOTTOM)
    // SMS has 192 lines
    // GG  has 144 lines
    // gg : Line starts at line 24
    // sms: Line starts at line 0
    // Emulator loops from scanline 0 to 261
    // Audio processing is per frame, not per line
#if 0
#if !HSTX
#if EXT_AUDIO_IS_ENABLED
    // i2s_audio will be output per frame if external audio is enabled
    if (settings.flags.useExtAudio == 0)
    {
        processaudio(line);
    }
#else
    processaudio(line);
#endif
#endif
#endif
    // Adjust line number to center the emulator display
    line += MARGINTOP;
    // Only render lines that are visible on the screen. PicoDVI's line queue leaves a top and
    // bottom margin; a framebuffer has none, so a 224-line picture fits whole (render_full_224).
    if (Frens::Video::fbActive() ? (line < 0 || line >= 240) : (line < MARGINTOP || line >= 240 - MARGINBOTTOM))
        return;
    Frens::Video::Line ln;
    Frens::Video::lineBegin(ln, line);
    uint16_t *currentLineBuf = ln.px;
    if (buffer)
    {
        uint16_t *sbuffer = currentLineBuf + 32 + (IS_GG ? 48 : 0);
        for (int i = screenCropX; i < BMP_WIDTH - screenCropX; i++)
        {
            sbuffer[i - screenCropX] = palette444[(buffer[i + BMP_X_OFFSET]) & 31];
        }
#if FRENS_VIDEO_PICODVI && !FRENS_VIDEO_FB_RUNTIME
        if (IS_GG)
        {
            // The frame rate is beside a Game Gear picture, and this buffer may have had it: wipe it
            __builtin_memset(currentLineBuf + fpsLeftMargin, 0, 2 * 8 * sizeof(WORD));
        }
#endif
    }
#if FRENS_VIDEO_LINE_QUEUE
#if FRENS_VIDEO_FB_RUNTIME
    else if (ln.lb)
#else
    else
#endif
    {
        // A queued line buffer still holds an old line: clear it. A framebuffer row keeps its picture.
        __builtin_memset(currentLineBuf + 32, 0, 512);
    }
#endif
    // Display frame rate
    if (settings.flags.displayFrameRate && line >= fpsTop && line < fpsTop + 8)
    {
        WORD *fpsBuffer = currentLineBuf + fpsLeftMargin;
        int rowInChar = line - fpsTop;
        for (auto i = 0; i < 2; i++)
        {
            char firstFpsDigit = fpsString[i];
            char fontSlice = getcharslicefrom8x8font(firstFpsDigit, rowInChar);
            for (auto bit = 0; bit < 8; bit++)
            {
                if (fontSlice & 1)
                {
                    *fpsBuffer++ = fpsfgcolor;
                }
                else
                {
                    *fpsBuffer++ = fpsbgcolor;
                }
                fontSlice >>= 1;
            }
        }
    }

    Frens::Video::lineEnd(ln, line);
    return;
}

void system_load_sram(void)
{
    char pad[FF_MAX_LFN];
    FILINFO fno;
    char fileName[FF_MAX_LFN];
    strcpy(fileName, Frens::GetfileNameFromFullPath(romName));
    Frens::stripextensionfromfilename(fileName);

    snprintf(pad, FF_MAX_LFN, "%s/%s.SAV", GAMESAVEDIR, fileName);

    FIL fil;
    FRESULT fr;

    size_t bytesRead;
    if (!sms.sram)
    {
        snprintf(ErrorMessage, ERRORMESSAGESIZE, "sms.sram is NULL, cannot load SRAM");
        printf("%s\n", ErrorMessage);
        return;
    }
    printf("Load SRAM from %s\n", pad);
    fr = f_stat(pad, &fno);
    if (fr == FR_NO_FILE)
    {
        printf("No save file found, skipping load.\n");
        return;
    }
    if (fr != FR_OK)
    {
        snprintf(ErrorMessage, ERRORMESSAGESIZE, "f_stat() failed on save file: %d", fr);
        printf("%s\n", ErrorMessage);
        return;
    }
    if (fno.fsize != SRAMSIZEBYTES)
    {
        snprintf(ErrorMessage, ERRORMESSAGESIZE, "Save file size mismatch: %d != %d", fno.fsize, SRAMSIZEBYTES);
        printf("%s\n", ErrorMessage);
        return;
    }

    printf("Loading save file %s\n", pad);
    fr = f_open(&fil, pad, FA_READ);
    if (fr == FR_OK)
    {
        fr = f_read(&fil, sms.sram, SRAMSIZEBYTES, &bytesRead);
        if (fr == FR_OK)
        {
            printf("Savefile read from disk %d bytes\n", bytesRead);
            sms.save = 1;
        }
        else
        {
            snprintf(ErrorMessage, ERRORMESSAGESIZE, "Cannot read save file: %d %d/%d read", fr, bytesRead, SRAMSIZEBYTES);
            printf("%s\n", ErrorMessage);
        }
    }
    else
    {
        snprintf(ErrorMessage, ERRORMESSAGESIZE, "Cannot open save file: %d", fr);
        printf("%s\n", ErrorMessage);
    }
    f_close(&fil);
}

void system_save_sram()
{
    char pad[FF_MAX_LFN];
    char fileName[FF_MAX_LFN];
    printf("system_save_sram: Saving SRAM\n");
    strcpy(fileName, Frens::GetfileNameFromFullPath(romName));
    Frens::stripextensionfromfilename(fileName);
    // SG-1000 carts have no battery RAM; sms.sram is smaller working RAM there
    if (!sms.save || IS_SG)
    {
        printf("SRAM not updated.\n");
        return;
    }
    snprintf(pad, FF_MAX_LFN, "%s/%s.SAV", GAMESAVEDIR, fileName);
    printf("Save SRAM to %s\n", pad);
    FIL fil;
    FRESULT fr;
    fr = f_open(&fil, pad, FA_CREATE_ALWAYS | FA_WRITE);
    if (fr != FR_OK)
    {
        snprintf(ErrorMessage, ERRORMESSAGESIZE, "Cannot open save file: %d", fr);
        printf("%s\n", ErrorMessage);
        return;
    }
    size_t bytesWritten;
    fr = f_write(&fil, sms.sram, SRAMSIZEBYTES, &bytesWritten);
    if (bytesWritten < SRAMSIZEBYTES)
    {
        snprintf(ErrorMessage, ERRORMESSAGESIZE, "Error writing save: %d %d/%d written", fr, bytesWritten, SRAMSIZEBYTES);
        printf("%s\n", ErrorMessage);
    }
    f_close(&fil);
    printf("done\n");
}

void loadoverlay()
{
#if PICO_RP2350
    if (!Frens::isFrameBufferUsed())
    {
        return;
    }
    char CRC[9];
    static const char *borderdirs = "ABCDEFGHIJKLMNOPQRSTUVWY";
    static char PATH[FF_MAX_LFN + 1];
    static char CHOSEN[FF_MAX_LFN + 1];
    if (ggBezel == GG_BEZEL_OFF)
    {
        Frens::clearOverLay();
        return;
    }
    // only Game Gear has default overlay
    char *overlay = (cartType == TYPE_GG) ?
#if !HSTX
                               (char *)EmuOverlay_444
                               :
#else
                               (char *)EmuOverlay_555
                               :
#endif
                               nullptr;
    // int fldIndex;
    // if (settings.flags.borderMode == DEFAULTBORDER)
    // {

    //     Frens::loadOverLay(nullptr, overlay);
    //     return;
    // }

    // if (settings.flags.borderMode == THEMEDBORDER)
    // {
    snprintf(CRC, sizeof(CRC), "%08X", Frens::getCrcOfLoadedRom());
    snprintf(CHOSEN, (FF_MAX_LFN + 1) * sizeof(char), "/metadata/SMS/Images/Bezels/%c/%s%s", CRC[0], CRC, FILEXTFORSEARCH);
    //}
    // else
    // {
    //     fldIndex = (rand() % strlen(borderdirs));
    //     snprintf(PATH, (FF_MAX_LFN + 1) * sizeof(char), "/metadata/SMS/Images/Borders/%c", borderdirs[fldIndex]);
    //     printf("Scanning random folder: %s\n", PATH);
    //     FRESULT fr = Frens::pick_random_file_fullpath(PATH, CHOSEN, (FF_MAX_LFN + 1) * sizeof(char));
    //     if (fr != FR_OK)
    //     {
    //         printf("Failed to pick random file from %s: %d\n", PATH, fr);
    //         Frens::loadOverLay(nullptr, overlay);
    //         return;
    //     }
    // }
    const bool console = overlay && ggBezel == GG_BEZEL_CONSOLE;
    printf("Loading bezel: %s\n", console ? "Game Gear console" : CHOSEN);
#if HSTX && HSTX_ZOOM
    // SideBezelGG: beside a magnified Game Gear picture, in place of overlay
    Frens::loadOverLay(console ? nullptr : CHOSEN, overlay, overlay ? &SideBezelGG : nullptr);
#else
    Frens::loadOverLay(console ? nullptr : CHOSEN, overlay);
#endif
#endif
}

// The sound of the frame that was just emulated
static void inline sendAudioFrame()
{
#if EXT_AUDIO_IS_ENABLED
    if (settings.flags.useExtAudio == 1 || Frens::isHeadPhoneJackConnected())
    {
        processaudioPerFrameI2S();
        return;
    }
#endif
    processaudioPerFrameDisplay();
}

static inline int ProcessAfterFrameIsRendered()
{
    Frens::pollHeadPhoneJack();
    // A frame per picture: 60 Hz, a real NTSC console runs at 59.92.
    Frens::PaceFrames60fps(false, false, true);
#if HSTX
    sendAudioFrame(); // at the same moment of every frame: see Frens::soundFrameSamples()
#endif
    //Frens::waitForVSync();
#if NES_PIN_CLK != -1
    nespad_read_start();
#endif
    auto count = Frens::Video::frameCount();
    auto onOff = hw_divider_s32_quotient_inlined(count, 60) & 1;
    Frens::blinkLed(onOff);
#if NES_PIN_CLK != -1
    nespad_read_finish(); // Sets global nespad_state var
#endif
    // nespad_read_finish(); // Sets global nespad_state var
    tuh_task();
    // Frame rate calculation
    if (settings.flags.displayFrameRate)
    {
        // 1-second windowed average, as pico-pcePlus does. A per-frame value jitters by one around
        // 60 where frames are paced by lines rather than by a vsync (the RP2040 LCDs), and on the
        // Pico-Eval-Board, which shows the even rows of one frame and the odd rows of the next, the
        // two values then mix into an unreadable digit.
        static uint32_t fpsFrames = 0;
        fpsFrames++;
        const uint32_t elapsed_us = Frens::time_us() - start_tick_us;
        if (elapsed_us >= 1000000)
        {
            fps = (uint32_t)((fpsFrames * 1000000ull + elapsed_us / 2) / elapsed_us);
            if (fps > 99)
                fps = 99; // two digits
            fpsFrames = 0;
            start_tick_us = Frens::time_us();
            fpsString[0] = '0' + (fps / 10);
            fpsString[1] = '0' + (fps % 10);
        }
    }
#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
    // Poll Wii pad once per frame (function called once per rendered frame)
    wiipad_raw_cached = wiipad_read();
#endif
#if ENABLE_VU_METER
    if (isVUMeterToggleButtonPressed())
    {
        settings.flags.enableVUMeter = !settings.flags.enableVUMeter;
        // FrensSettings::savesettings();
        // printf("VU Meter %s\n", settings.flags.enableVUMeter ? "enabled" : "disabled");
        turnOffAllLeds();
    }
#endif
    if (showSettings)
    {
        showSettings = false;
#if HSTX && HSTX_ZOOM
        applyZoom(false);    // the menu draws at the normal layout
        sms_settings_save(); // a size chosen with SELECT + Button1/2
#endif
        int rval = showSettingsMenu(true);
        if (rval == 3)
        {
            reset = true;
            if (isAutoSaveStateConfigured())
            {
                loadSaveStateMenu = true;
                quickSaveAction = SaveStateTypes::SAVE_AND_EXIT;
            }
        }
        if (rval == 4)
        {
            loadSaveStateMenu = true;
            quickSaveAction = SaveStateTypes::NONE;
        }
        if ( rval == 5)
        {
            reset = resetGame = true;
        }
#if HSTX && HSTX_ZOOM
        if (!reset && !loadSaveStateMenu)
        {
            applyZoom(true); // back in the game, at the size chosen in the menu
        }
#endif
        loadoverlay(); // at the size of the game already
    }
    if (loadSaveStateMenu)
    {
        if (quickSaveAction == SaveStateTypes::LOAD_AND_START)
        {
            if (framesbeforeAutoStateIsLoaded > 0)
            {
                --framesbeforeAutoStateIsLoaded; // let the emulator run for a few frames before loading state
            }
        }
        else
        {
            framesbeforeAutoStateIsLoaded = 0;
        }
        if (framesbeforeAutoStateIsLoaded == 0)
        {

            char msg[24];
            snprintf(msg, sizeof(msg), "CRC %08X", Frens::getCrcOfLoadedRom());
#if HSTX && HSTX_ZOOM
            if (zoomOn)
            {
                applyZoom(false); // the save state screen draws at the normal layout
            }
#endif
            if (showSaveStateMenu(Emulator_SaveState, Emulator_LoadState, msg, quickSaveAction) == false)
            {
                reset = true;
            };
            loadSaveStateMenu = false;
#if HSTX && HSTX_ZOOM
            if (!reset)
            {
                applyZoom(true);
            }
#endif
            loadoverlay();
        }

    }
#if PICO_RP2350
    bool newBezel = false;
#if HSTX && HSTX_ZOOM
    // A Master System game switched to or from the 224-line mode: move the window
    if (zoomOn && cartType != TYPE_GG && smsZoomModes[smsZoom] != HSTX_ZOOM_OFF && IS_224_MODE != zoom224)
    {
        applyZoom(true);
        newBezel = true; // it depends on the size
    }
#endif
    // A Master System game left the 224-line mode. With render_full_224 its
    // picture covered rows 8..231, so bring back the bezel around the 192 lines.
    const bool is224 = render_full_224 && cartType != TYPE_GG && IS_224_MODE;
    if (newBezel || (shown224 && !is224))
    {
        loadoverlay();
    }
    shown224 = is224;
#endif
    return count;
}

static DWORD prevButtons[2]{};
static DWORD prevButtonssystem[2]{};
static DWORD prevOtherButtons[2]{};

#define OTHER_BUTTON1 (0b1)
#define OTHER_BUTTON2 (0b10)

#define NESPAD_SELECT (0x04)
#define NESPAD_START (0x08)
#define NESPAD_UP (0x10)
#define NESPAD_DOWN (0x20)
#define NESPAD_LEFT (0x40)
#define NESPAD_RIGHT (0x80)
#define NESPAD_A (0x01)
#define NESPAD_B (0x02)

void processinput(DWORD *pdwPad1, DWORD *pdwPad2, DWORD *pdwSystem, bool ignorepushed, char *gamepadType)
{
    // pwdPad1 and pwdPad2 are only used in menu and are only set on first push
    *pdwPad1 = *pdwPad2 = *pdwSystem = 0;

    int smssystem[2]{};
    unsigned long pushed, pushedsystem, pushedother;
    bool usbConnected = false;

    // Button Layout (as in pico-infonesPlus): the game plays its button 1 and 2 on
    // NES B and A, Button1 and Button2 of every controller. With SNES, a controller
    // with four face buttons plays them on its left and bottom button (SNES Y and
    // B) instead. Only the game sees that (gamebuttons below): smsbuttons keeps A
    // and B as Button 1 and 2 for the button combinations, so they work in both
    // layouts like the menu does.
    const bool snesLayout = settings.flags.snesButtonLayout;
#if NES_PIN_CLK != -1
    // NES B and A of a GPIO pad (NESPAD_B, NESPAD_A). A NES pad shifts them out
    // that way; a SNES pad puts its B and Y there, which is the SNES layout. In the
    // NES layout a SNES pad's B and A are taken by name instead.
    auto nespadGameBits = [](int padnum, bool layoutSnes) -> int
    {
        if (layoutSnes || nespad_padtype[padnum] != NESPAD_TYPE_SNES)
        {
            return nespad_states[padnum];
        }
        const uint16_t ext = nespad_states_ext[padnum];
        int v = ext & (NESPAD_SELECT | NESPAD_START | NESPAD_UP | NESPAD_DOWN | NESPAD_LEFT | NESPAD_RIGHT);
        if (ext & (1u << 8)) v |= NESPAD_A;
        if (ext & (1u << 0)) v |= NESPAD_B;
        return v;
    };
#endif
#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
    // wiipad_read() has a (right) in bit 0, b (bottom) in bit 1 and y (left) in bit 9.
    const int wiiGameBits = snesLayout ? ((wiipad_raw_cached & ~(NESPAD_A | NESPAD_B)) |
                                          (wiipad_raw_cached & NESPAD_B ? NESPAD_A : 0) |
                                          (wiipad_raw_cached & (1 << 9) ? NESPAD_B : 0))
                                       : wiipad_raw_cached;
#endif
    for (int i = 0; i < 2; i++)
    {
        int nespadbuttons = 0;
        int nespadgame = 0; // NES B and A for the game, see above
        auto &dst = (i == 0) ? *pdwPad1 : *pdwPad2;
        auto &gp = io::getCurrentGamePadState(i);
        if (i == 0)
        {
            usbConnected = gp.isConnected();
            if (gamepadType)
            {
                strcpy(gamepadType, gp.GamePadName);
            }
        }
        // The handheld's own buttons (FRENS_GPIO_GAMEPAD, else none) are player 1's too:
        // a pad with two game buttons in the NES layout, whatever the Button Layout.
        const uint32_t local = (i == 0) ? io::readGpioGamePad() : 0;
        const uint32_t buttons = gp.buttons | local;
        int smsbuttons = (buttons & io::GamePadState::Button::LEFT ? INPUT_LEFT : 0) |
                         (buttons & io::GamePadState::Button::RIGHT ? INPUT_RIGHT : 0) |
                         (buttons & io::GamePadState::Button::UP ? INPUT_UP : 0) |
                         (buttons & io::GamePadState::Button::DOWN ? INPUT_DOWN : 0) |
                         (buttons & io::GamePadState::Button::A ? INPUT_BUTTON1 : 0) |
                         (buttons & io::GamePadState::Button::B ? INPUT_BUTTON2 : 0) | 0;
        // The game's buttons: NES B and A, the left and bottom button of a pad with
        // four face buttons in the SNES layout.
        const bool fourSnes = snesLayout && gp.snesFaceButtons;
        const int nesB = fourSnes ? io::GamePadState::Button::Y : io::GamePadState::Button::B;
        const int nesA = fourSnes ? io::GamePadState::Button::B : io::GamePadState::Button::A;
        int gamebuttons = (smsbuttons & (INPUT_UP | INPUT_DOWN | INPUT_LEFT | INPUT_RIGHT)) |
                          (gp.buttons & nesB ? INPUT_BUTTON1 : 0) |
                          (gp.buttons & nesA ? INPUT_BUTTON2 : 0) |
                          (local & io::GamePadState::Button::B ? INPUT_BUTTON1 : 0) |
                          (local & io::GamePadState::Button::A ? INPUT_BUTTON2 : 0);
        int otherButtons = (buttons & io::GamePadState::Button::X ? OTHER_BUTTON1 : 0) |
                           (buttons & io::GamePadState::Button::Y ? OTHER_BUTTON2 : 0) | 0;
        smssystem[i] =
            (buttons & io::GamePadState::Button::SELECT ? INPUT_PAUSE : 0) |
            (buttons & io::GamePadState::Button::START ? INPUT_START : 0) |
            0;

#if NES_PIN_CLK != -1
        // When USB controller is connected both NES ports act as controller 2
        if (usbConnected)
        {
            if (i == 1)
            {
                nespadbuttons = nespadbuttons | nespad_states[1] | nespad_states[0];
                nespadgame = nespadgame | nespadGameBits(1, snesLayout) | nespadGameBits(0, snesLayout);
            }
        }
        else
        {
            nespadbuttons |= nespad_states[i];
            nespadgame |= nespadGameBits(i, snesLayout);
        }
#endif
// When USB controller is connected  wiipad acts as controller 2
#if WII_PIN_SDA >= 0 and WII_PIN_SCL >= 0
        if (usbConnected)
        {
            if (i == 1)
            {
                nespadbuttons |= wiipad_raw_cached;
                nespadgame |= wiiGameBits;
            }
        }
        else // if no USB controller is connected, wiipad acts as controller 1
        {
            if (i == 0)
            {
                nespadbuttons |= wiipad_raw_cached;
                nespadgame |= wiiGameBits;
            }
        }
#endif
        if (nespadbuttons > 0)
        {
            smsbuttons |= ((nespadbuttons & NESPAD_UP ? INPUT_UP : 0) |
                           (nespadbuttons & NESPAD_DOWN ? INPUT_DOWN : 0) |
                           (nespadbuttons & NESPAD_LEFT ? INPUT_LEFT : 0) |
                           (nespadbuttons & NESPAD_RIGHT ? INPUT_RIGHT : 0) |
                           (nespadbuttons & NESPAD_A ? INPUT_BUTTON1 : 0) |
                           (nespadbuttons & NESPAD_B ? INPUT_BUTTON2 : 0) | 0);
            smssystem[i] |= ((nespadbuttons & NESPAD_SELECT ? INPUT_PAUSE : 0) |
                             (nespadbuttons & NESPAD_START ? INPUT_START : 0) | 0);
        }
        if (nespadgame > 0)
        {
            gamebuttons |= ((nespadgame & NESPAD_UP ? INPUT_UP : 0) |
                            (nespadgame & NESPAD_DOWN ? INPUT_DOWN : 0) |
                            (nespadgame & NESPAD_LEFT ? INPUT_LEFT : 0) |
                            (nespadgame & NESPAD_RIGHT ? INPUT_RIGHT : 0) |
                            (nespadgame & NESPAD_B ? INPUT_BUTTON1 : 0) |
                            (nespadgame & NESPAD_A ? INPUT_BUTTON2 : 0) | 0);
        }

        // if (gp.buttons & io::GamePadState::Button::SELECT) printf("SELECT\n");
        // if (gp.buttons & io::GamePadState::Button::START) printf("START\n");
        input.pad[i] = gamebuttons;
        auto p1 = smssystem[i];
        if (ignorepushed == false)
        {
            pushed = smsbuttons & ~prevButtons[i];
            pushedsystem = smssystem[i] & ~prevButtonssystem[i];
            pushedother = otherButtons & ~prevOtherButtons[i];
        }
        else
        {
            pushed = smsbuttons;
            pushedsystem = smssystem[i];
            pushedother = otherButtons;
        }
        if (p1 & INPUT_PAUSE)
        {
            if (pushedsystem & INPUT_START)
            {
                // system_save_sram();
                // reset = true;
                // printf("Reset pressed\n");
                FrensSettings::savesettings();
                showSettings = true;
            }
            else if (pushed & INPUT_LEFT)
            {
                // Toggle audio output, ignore if HSTX is enabled, because HSTX must use external audio
#if EXT_AUDIO_IS_ENABLED && !HSTX
                settings.flags.useExtAudio = !settings.flags.useExtAudio;
                if (settings.flags.useExtAudio)
                {
                    printf("Using I2S Audio\n");
                }
                else
                {
                    printf("Using DVIAudio\n");
                }

#elif !FRENS_LCD
                settings.flags.useExtAudio = 0;
#endif
                // On the LCD (FRENS_LCD) sound always goes to the DAC: there is no HDMI audio to
                // switch to.
                //FrensSettings::savesettings();
            }
            else if (pushed & INPUT_UP)
            {
#if !HSTX
                scaleMode8_7_ = Frens::screenMode(-1);
#else
                Frens::toggleScanLines();
#endif
            }
            else if (pushed & INPUT_DOWN)
            {
#if !HSTX
                scaleMode8_7_ = Frens::screenMode(+1);
#else
                Frens::toggleScanLines();
#endif
            }
#if HSTX && HSTX_ZOOM
            else if (pushed & (INPUT_BUTTON1 | INPUT_BUTTON2))
            {
                // Picture size of the running system: Button1 the next, Button2 the previous
                const bool gg = cartType == TYPE_GG;
                int &choice = gg ? ggZoom : smsZoom;
                const int count = gg ? COUNT_OF(ggZoomModes) : COUNT_OF(smsZoomModes);
                choice = (choice + ((pushed & INPUT_BUTTON1) ? 1 : count - 1)) % count;
                applyZoom(true);
                if (gg || zoom224)
                {
                    loadoverlay(); // wipe the frame rate digits at their old position; the bezel depends on the size
                }
            }
#endif
#if ENABLE_VU_METER
            else if (pushed & INPUT_RIGHT)
            {
                settings.flags.enableVUMeter = !settings.flags.enableVUMeter;
                //FrensSettings::savesettings();
                // printf("VU Meter %s\n", settings.flags.enableVUMeter ? "enabled" : "disabled");
                turnOffAllLeds();
            }
#endif
        }
        if (p1 & INPUT_START)
        {
            // Toggle frame rate display
            if (pushed & INPUT_BUTTON1)
            {
                settings.flags.displayFrameRate = !settings.flags.displayFrameRate;
                printf("FPS: %s\n", settings.flags.displayFrameRate ? "ON" : "OFF");
                // FrensSettings::savesettings();
            }
            else if (pushed & INPUT_UP)
            {
                loadSaveStateMenu = true;
                quickSaveAction = SaveStateTypes::LOAD;
            }
            else if (pushed & INPUT_DOWN)
            {
                loadSaveStateMenu = true;
                quickSaveAction = SaveStateTypes::SAVE;
            }
            else if (pushed & INPUT_LEFT)
            {
#if FRENS_VOLUME_CONTROL
                settings.volumeLevel = std::max(FRENS_VOLUME_MIN, settings.volumeLevel - 1);
                Frens::setVolume(settings.volumeLevel);
#endif
            }
            else if (pushed & INPUT_RIGHT)
            {
#if FRENS_VOLUME_CONTROL
                settings.volumeLevel = std::min(FRENS_VOLUME_MAX, settings.volumeLevel + 1);
                Frens::setVolume(settings.volumeLevel);
#endif
            }
        }
        prevButtons[i] = smsbuttons;
        prevButtonssystem[i] = smssystem[i];
        prevOtherButtons[i] = otherButtons;
        // return only on first push
        if (pushed)
        {
            dst = smsbuttons;
        }
        if (pushedother)
        {
            if (pushedother & OTHER_BUTTON1)
            {
                printf("Other 1\n");
            }
            if (pushedother & OTHER_BUTTON2)
            {
                printf("Other 2\n");
            }
        }
    }
    input.system = *pdwSystem = smssystem[0] | smssystem[1];
    // return only on first push
    if (reset)
    {
        system_save_sram();
    }
    if (pushedsystem)
    {
        *pdwSystem = smssystem[0] | smssystem[1];
    }
}
//static DWORD *OLD_Pad1 = nullptr;
// The size before the bezel, so that the bezel does not show at another size first. Not part of
// process(), which is in SRAM.
static void __attribute__((noinline)) startPicture()
{
#if HSTX
    memset(Frens::Video::fbBase(), 0, SCREENWIDTH * SCREENHEIGHT * sizeof(WORD));
#endif
#if HSTX && HSTX_ZOOM
    applyZoom(true);
#endif
    loadoverlay();
    Frens::PaceFrames60fps(true); // loading took time
}

void in_ram(process)(void)
{

    DWORD pdwPad1, pdwPad2, pdwSystem; // have only meaning in menu
    // print address of pwdPad1 for debugging purposes
    //printf("pwdPad1 address: %p\n", (void *)&pdwPad1);
    // if (OLD_Pad1 != nullptr)
    // {
    //     // calculate offset between old and new address
    //     ptrdiff_t offset = (char *)&pdwPad1 - (char *)OLD_Pad1;
    //     printf("Offset between old and new pwdPad1: %ld bytes\n",offset);
    // }
    // OLD_Pad1 = &pdwPad1;
#if PICO_RP2350
    shown224 = false;
#endif
    startPicture();
    while (reset == false)
    {
        processinput(&pdwPad1, &pdwPad2, &pdwSystem, false, nullptr);
#if PICO_RP2350
        // FM is offered on HSTX boards only (MOPT_FM_AUDIO); ignore a setting saved on another board.
        sms.use_fm = HSTX && settings.flags.useFM;
#endif
        sms_frame(0);
#if !HSTX
        sendAudioFrame();
#endif
        ProcessAfterFrameIsRendered();
    }
#if HSTX && HSTX_ZOOM
    applyZoom(false);    // the rom browser draws at the normal layout
    sms_settings_save(); // a size chosen with SELECT + Button1/2
#endif
}

static char selectedRom[FF_MAX_LFN];
/// @brief
/// Start emulator. Emulator does not run well in DEBUG mode, lots of red screen flicker. In order to keep it running fast enough, we need to run it in release mode or in
/// RelWithDebugInfo mode.
/// @return
int main()
{

    romName = selectedRom;
    ErrorMessage[0] = selectedRom[0] = 0;

    int fileSize = 0;
    cartType = TYPE_SMS;

    vreg_voltage voltage = VREG_VOLTAGE_1_20;
#if HSTX
    Frens::FlashParams *flashParams;
    // assign flashParams to point to flash location
    bool freqOverruled = false;
    flashParams = (Frens::FlashParams *)FLASHPARAM_ADDRESS;
    if ( Frens::validateFlashParams(*flashParams) ) {
        CPUFreqKHz = flashParams->cpuFreqKHz;
        voltage = flashParams->voltage;
        freqOverruled = true;
    }
#endif
    Frens::setClocksAndStartStdio(CPUFreqKHz, voltage);


    printf("==========================================================================================\n");
    printf("Pico-SMS+ %s\n", SWVERSION);
    printf("Build date: %s\n", __DATE__);
    printf("Build time: %s\n", __TIME__);
    printf("CPU freq: %d kHz\n", clock_get_hz(clk_sys) / 1000);
    printf("Stack size: %d bytes\n", PICO_STACK_SIZE);
    printf("==========================================================================================\n");
    printf("Starting up...\n");
    FrensSettings::initSettings(FrensSettings::emulators::SMS);
    // Note:
    //     - When using framebuffer, AUDIOBUFFERSIZE must be increased to 1024
    //     - Top and bottom margins are reset to zero
    isFatalError = !Frens::initAll(selectedRom, CPUFreqKHz, MARGINTOP, MARGINBOTTOM, AUDIOBUFFERSIZE, false, true);
#if PICO_RP2350
    render_full_224 = Frens::isFrameBufferUsed(); // a 224-line picture fits whole (render.h)
#endif
#if HSTX
    // YM2413 FM needs the max clock, which the menu switches to by writing FlashParams.
    // The settings can still say FM is on while the board runs at the normal clock: after
    // an update that moved FlashParams (they sit right after the binary), or with an SD
    // card from another board. pico_shared's reconcileSettingsWithFlashParams() does this
    // for Overclock only, so do the same for FM: turn it off, and leave switching it on
    // again to the menu.
    if (!isFatalError && settings.flags.useFM && CPUFreqKHz != Frens::getMaxFreqKHz())
    {
        printf("YM2413 FM is on in the settings but the board runs at %lu kHz, turning it off.\n",
               (unsigned long)CPUFreqKHz);
        settings.flags.useFM = 0;
        FrensSettings::savesettings();
    }
#endif
    // Must go through applyScreenMode on both display paths: it is the only
    // place that pushes scanline *type* and aspect ratio to the HSTX driver as
    // well as the on/off bit. Calling hstx_setScanLines() directly here left
    // type/aspect at their power-on defaults until the first menu exit, so a
    // game started straight from boot (non-PSRAM builds reboot into the rom,
    // skipping the menu entirely) rendered with the wrong scanline settings.
    // It also read flags.scanlineOn, the legacy toggle this port hides and
    // nothing writes any more - screenMode owns scanlines now.
    // The screen modes first: on the RP2040 LCD applyScreenMode() asks them whether the picture
    // is 256 pixels wide (Frens::lcdViewsOffered()).
    g_settings_visibility = g_settings_visibility_sms;
    g_available_screen_modes = g_available_screen_modes_sms;
    scaleMode8_7_ = Frens::applyScreenMode(settings.screenMode);
    bool showSplash = true;
#if PICO_RP2350
    sms_settings_load();
    menuSetEmulatorOptions(smsOptions, COUNT_OF(smsOptions));
#endif
    while (true)
    {
        #if 1
        if (strlen(selectedRom) == 0 || reset == true )
        {
            // Free the previous game before the menu lists the directory: the list leaves out games that
            // do not fit in the free PSRAM, which would be the 4 MB game that was just played.
            // Without PSRAM this is an address in flash.
            if (Frens::isPsramEnabled())
            {
                Frens::f_free((void *)ROM_FILE_ADDR);
                ROM_FILE_ADDR = 0;
            }
            menu("Pico-SMS+", ErrorMessage, isFatalError, showSplash, ".sms .gg .sg", selectedRom);
            // returns only when PSRAM is enabled,
            printf("Selected rom from menu: %s\n", selectedRom);
        }
        #endif
        reset = false;
        fileSize = 0;
        cartType = TYPE_SMS;
        //EXT_AUDIO_MUTE_INTERNAL_SPEAKER(settings.flags.fruitJamEnableInternalSpeaker == 0);
        if (Frens::isPsramEnabled())
        {
            // The rom is already in PSRAM and selectedRom holds its full path.
            // Its size comes from the file, as without PSRAM: SG-1000 roms, many
            // MSX conversions and homebrew games have no "TMR SEGA" header.
            FILINFO fno;
            if (f_stat(selectedRom, &fno) == FR_OK)
            {
                fileSize = fno.fsize;
            }
            if (fileSize == 0)
            {
                // No rom loaded, continue to menu
                printf("No rom loaded, continuing to menu\n");
                selectedRom[0] = 0;
                continue;
            }
        }
        else
        {
            FRESULT fr;
            FIL file;
            fr = f_open(&file, selectedRom, FA_READ);
            if (fr != FR_OK)
            {
                snprintf(ErrorMessage, 40, "Cannot open rom %d", fr);
                printf("%s\n", ErrorMessage);
                selectedRom[0] = 0;
                continue;
            }
            fileSize = f_size(&file);
            f_close(&file);
        }
        printf("Now playing: %s (%d bytes)\n", selectedRom, fileSize);
        // The extension gives the type, not the region code in the header.
        // Game Gear cartridges that run in Master System mode, such as Castle of
        // Illusion and Predator 2, are .sms files with a Game Gear region, and
        // betas such as those of Chuck Rock and Chicago Syndicate are .gg files
        // with a Master System one. Either way round the colours come out wrong.
        if (Frens::cstr_endswith(selectedRom, ".gg"))
        {
            cartType = TYPE_GG;
        }
        else if (Frens::cstr_endswith(selectedRom, ".sg"))
        {
            cartType = TYPE_SG;
        }
        if (cartType == TYPE_GG)
        {
            printf("Game Gear rom detected\n");
        }
        else if (cartType == TYPE_SG)
        {
            printf("SG-1000 rom detected\n");
        }
        else
        {
            printf("Master System rom detected\n");
        }
        if (isAutoSaveStateConfigured())
        {
            char tmpPath[40];
            getAutoSaveStatePath(tmpPath, sizeof(tmpPath));
            printf("Auto-save is configured found for this ROM (%s)\n", tmpPath);
            if (Frens::fileExists(tmpPath))
            {
                printf("Auto-save state found for this ROM (%s)\n", tmpPath);
                printf("Loading auto-save state...\n");
                loadSaveStateMenu = true;
                quickSaveAction = SaveStateTypes::LOAD_AND_START;
                framesbeforeAutoStateIsLoaded = 120; // wait 2 seconds before loading auto state
            }
            else
            {
                printf("No auto-save state found for this ROM.\n");
            }
        }
        else
        {
            printf("No auto-save configured for this ROM.\n");
        }
        do {
            reset = resetGame = false;
          
            load_rom(ROM_FILE_ADDR, fileSize, cartType);
            // Initialize all systems and power on
            system_init(SMS_AUD_RATE);
            // load state if any
            // system_load_state();
            system_reset();
            printf("Starting game\n");
                        // After a non-PSRAM reboot the monitor needs time to sync with the
            // fresh HDMI signal.  Without a delay the FDS BIOS intro animation
            // plays while the display is still dark.  Only needed on the very
            // first launch (showSplash is true); resets keep the link up.
            // This also benefits RP2040/RP2350: .nsf files don't clip sound at the start, roms that 
            // start with sound also don't clip sound.
            if (showSplash && !Frens::isPsramEnabled())
            {
                showSplash = false;
                printf("Feeding blank frames for display sync...\n");
                menuPumpBlankFrames(180);
            }
            Frens::PaceFrames60fps(true); 
            process();
            system_shutdown();
        } while (resetGame);
        selectedRom[0] = 0;
        showSplash = false;
#if ENABLE_VU_METER
        turnOffAllLeds();
#endif
    }

    return 0;
}
