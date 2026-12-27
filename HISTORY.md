# History of changes

# v0.35.1 Release notes

## Fixes

- **Boards with a Raspberry Pi Pico (RP2040):** a fault in the video output could make the picture freeze. It was found in the Game Boy emulator, which uses the same video code.

_Correction (9 December 2026): the first version of these notes said this also fixes red lines flickering in Sonic the Hedgehog. It does not; that is a separate issue and is still open._

# v0.35 Release notes

## What's new

- **Picture size.** On boards with HSTX video, the picture can now be shown larger. Game Gear games: 3x, with the border still around it, or Fit, which fills the height of the screen. Master System and SG-1000 games: Fit, which fills the whole screen. Choose it under Game Gear size and Master System size in the settings menu, or press SELECT + Button1 or SELECT + Button2 during a game. Other boards are unchanged.

## Fixes

- **Master System games in the 224-line mode**, such as Micro Machines, now show the whole picture, centred, on RP2350 boards. Before, 12 lines were cut off and the picture sat too low.

# v0.34_bl

This version is built for [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader) only, and is included in its SD-card archive. It has no release of its own: without pico-bootLoader, keep using v0.34.

## What's new

- **Attract mode.** pico-bootLoader's new attract mode can now start the emulator with a random game from `/roms/SMS`. Press any button to play that game yourself.

## Changes

- Built with Pico SDK 2.3.1. This leaves a little more memory free, about 0.4 KB.
- On boards with HSTX video and no PSRAM, a progress bar is now shown while a game is written to flash, instead of a blank screen.

# v0.34 Release notes

## What's new

- **Pico Computer 3.** The emulator now runs on the [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3): HDMI, sound through HDMI or the audio jack, USB controllers, PSRAM, and NES or SNES controllers and a Wii Classic controller on the I/O header. The pin assignment may still change. See [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) in the pico-infonesPlus readme. Thanks to @javavi.
- **PCB for the Waveshare RP2350-PiZero.** The emulator now runs on a PCB for the Waveshare RP2350-PiZero, designed by @szuping: HDMI, sound through HDMI or the audio jack, a USB controller on the PIO-USB port, NES and SNES controller ports, and a socket for an ESP32 module that connects Bluetooth controllers through [BlueRetro](https://github.com/darthcloud/blueretro). The PCB design is not yet available. See [PCB with Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) in the pico-infonesPlus readme.

## Changes

- **NES and SNES controllers on the controller ports are now read with the same timing as a real console**, on all boards. Thanks to @javavi.
- Under pico-bootLoader, the settings menu entry that goes back to the bootloader is now called **Return to boot loader**.
- **Pico Computer 3** (updated 15 November 2026): the NES and SNES controllers on the I/O header moved to other pins. See [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) in the pico-infonesPlus readme for the new pins, and download `picosmsPlus_PicoComputer3_arm.uf2` again.

## Fixes

- **The picture no longer drops out in DVI mode.** On boards with HSTX video, with *Display Mode* set to DVI, the picture could randomly drop out.
- **No more flickering lines in DVI mode.** On boards with HSTX video, with *Display Mode* set to DVI, now and then a single line was shown shifted to the right for one frame.

# v0.33 Release notes

## Changes

- **The Video Clock Fix setting has been removed.** It is no longer needed, see below. On a board where it was turned on, a USB controller on the built-in USB port works again.
- **YM2413 FM** now raises the CPU clock to 384 MHz instead of 378 MHz.
- **USB keyboard in the menus.** Enter selects and Esc goes back.

## Fixes

- **No more dots or lines in the picture while YM2413 FM is on.** On boards with HSTX video, some TVs and monitors showed small dots or short dotted lines, for example on dark screens. The picture is now clean, and the built-in USB port can still be used for controllers and USB drive mode. Thanks to @szuping for the hint that led to this fix.
- **The YM2413 FM setting always matches the speed the board runs at.** After an update it could show ON while the board ran at the normal speed. It is then turned off; turn it on again in the settings menu.
- **YM2413 FM stays off on boards with PicoDVI video.** The setting is not offered on these boards, but a setting saved on another board with the same SD card could still turn it on.
- **USB controllers on the Adafruit Fruit Jam and other boards with PIO-USB are now found at every start.** On boards with an older RP2350 chip they were often not detected.

# v0.32.1 Release notes

## What's new

- **PicoNES PCB with SNES controller ports.** PCB design v2.8, designed by John Edgar Park ([@johnedgarpark](https://twitter.com/johnedgarpark)), has two SNES controller ports, so original SNES controllers plug in without an adapter cable. The Gerber file `pico_nesPCB_v2.8_SNES_PORTS.zip` is attached below. See [Custom PCBs](https://github.com/PicoPlus-devel/pico-smsplus#picones-pcb) in the readme.
- All PCB designs, with parts lists and pictures, are now described in the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md).

The binaries are the same as in v0.32.

# v0.32 Release notes

After updating, all settings return to their defaults once.

## What's new

- ~~**New setting: Video Clock Fix** (boards with HSTX video whose only USB port is the board's own, such as the Pimoroni Pico Plus 2, the Adafruit Metro RP2350 and the Murmulator M2). Turn it on if your TV or monitor shows small dots or lines in the picture while YM2413 FM is on. A USB controller can then no longer be used; use a NES, SNES or Wii controller instead.~~ Removed in v0.33.
- **Olimex RP2040-PICO-PC.** The emulator now runs on the [Olimex RP2040-PICO-PC](https://www.olimex.com/Products/MicroPython/PICO/RP2040-PICO-PC/) with a Raspberry Pi Pico 2: HDMI, sound through HDMI and the audio jack, a USB controller on the USB-A port and a NES or SNES controller on the UEXT connector. See [Olimex RP2040-PICO-PC](https://github.com/PicoPlus-devel/pico-infonesPlus#olimex-rp2040-pico-pc) in the pico-infonesPlus readme. Contributed by [DnCraptor](https://github.com/DnCraptor).

## Fixes

- **The Adafruit Fruit Jam now always uses the clean video clock**, which avoids the small dots or lines some TVs and monitors showed while YM2413 FM was on.
- **The Controller Test screen is now closed by holding SELECT + UP** for 2 seconds. SELECT + START conflicted with some 8BitDo wireless controllers.
- **The B button of the AliExpress SNES USB controller works without pressing Y first.**

# v0.31 Release notes

## Fixes

- **More homebrew games and Game Gear betas now start**, such as Pong Master, Snail2, Bomberman Boom, Ultima III and the Batman & Robin and Lion King betas.

# v0.30 Release notes

## What's new

- **Codemasters games.** Micro Machines, Micro Machines 2, Fantastic Dizzy, The Excellent Dizzy Collection, Cosmic Spacehead, Dinobasher, Ernie Els Golf, Pete Sampras Tennis, Dropzone, Man Overboard! and CJ Elephant Fugitive now work, on Master System and Game Gear. Ernie Els Golf keeps its saves on the SD card.
- **Taller picture of the Master System II.** Games that use it, such as the Codemasters games and Star Trek: The Next Generation on Game Gear, now show correctly. A few lines at the top and bottom are cut off.
- **MSX conversions and Korean releases.** Most of these now start instead of showing a black screen, among them Bosconian, Dig Dug, Galaga, Pac-Man, Zaxxon, FA Tetris, Pooyan, F-16 Fighting Falcon, Girl's Garden and Loretta no Shouzou.
- **Overscan fix in menu.** A new setting for TVs that cut off the edges of the screen. It leaves the top and bottom rows of the menus blank, and optionally the first and last columns as well. The change is shown right away in the settings menu.
- **More options on one page in the settings menu.** The color palette is now only shown while one of the menu color options is selected, which leaves room for more options on screen.
- **Quicker saving in the settings menu.** Press SELECT on any setting to jump straight to the SAVE/CANCEL/DEFAULT row.

## Fixes

- **No more black screen** in Ecco the Dolphin (Game Gear), Ace of Aces, Shadow Dancer, Aerial Assault and a few others.
- **Fewer crashes and stray pixels.** Some games, among them The New Zealand Story, James Bond 007: The Duel, Double Dragon and Hurricanes, could crash or show small graphics glitches.
- **Very small homebrew games no longer crash**, for example Pong Master.
- **Boards with PSRAM, such as the Fruit Jam:** games without a Sega header, among them many MSX conversions, no longer return to the menu. Game Gear games that run in Master System mode, such as Castle of Illusion and Predator 2, and the Chuck Rock and Chicago Syndicate betas now have the right colours.
- **Controller test screen** shows the controller outline and the list of controllers correctly again.

# v0.29 Release notes

## What's new

- **Sega SG-1000 games.** Roms with the `.sg` extension can now be played. Copy them to the SD card next to your Master System and Game Gear roms. Save states work as usual.
- The extension must be lowercase: rename files ending in `.SG` to `.sg`.
- **Metadata for SG-1000 games.** The [metadata pack](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest/download/SMSPlusMetadata.zip) now also contains box art, game information and themed bezels for SG-1000 games. The bezels are shown in-game on RP2350 boards. Download it again and extract it to the root of the SD card. Thanks again **Gavin Knight** ([DynaMight1124](https://github.com/DynaMight1124))
- **USB drive mode**: the settings menu can now show the SD card on your computer over USB, so you can add or remove games without taking the card out. Open the settings menu with SELECT from the game list, pick *USB drive mode*, then eject the drive on your computer when you are done. It is not available while a game is running. On some boards the screen stays dark while the card is on the computer, or the console restarts afterwards; the README explains which. See [USB drive mode](https://github.com/PicoPlus-devel/pico-smsplus#usb-drive-mode).

## Fixes

- **PSRAM is recognised reliably at start-up.** The check that identifies the PSRAM chip could occasionally miss it, and the board then behaved as if it had none.

## Other changes

- The last three entries of the settings menu are now always in the same order: Controller Test, Enter BOOTSEL Mode and USB drive mode.
- **The project has moved to the [PicoPlus-devel](https://github.com/PicoPlus-devel) organisation**, along with the sister emulators and the shared code. Nothing needs to be done about it: existing links, clones and bookmarks keep working, as GitHub forwards them to the new address.

# v0.28 Release notes

A maintenance release. It brings the shared menu and support code up to date; the emulator itself is unchanged. Upgrading is only a matter of flashing the new `.uf2` — your settings, saves and save states on the SD card are untouched.

## Fixes

- **DVI-only monitors show a picture again.** With **Display Mode** set to DVI, some older screens that accept DVI but not HDMI stayed black. They work again.
- **Clone Pico boards no longer crash at start-up.** Boards fitted with a cheaper flash chip than a genuine Raspberry Pi Pico could hang on power-on. The chip is now recognised and driven at a speed it can handle. Genuine Picos are unaffected.
- **Steadier start-up.** The board lets its power settle before switching to the higher clock speed.

# v0.27 Release notes

This release adds a recently played list, avoids re-flashing a rom that is
already in flash, adds SNES controller support on the GPIO controller port, and
updates the PicoNES PCB design. It also contains a number of display, settings
and menu fixes.

## What's new

### Recently played

The menu keeps a list of the last 20 games that were started, newest first. It is
opened with Button3 in the rom browser — X on a SNES controller, Y on XInput,
Triangle on PlayStation, C on Genesis, X on a Wii Classic pad — or from the new
**Recently played** entry at the top of the settings menu.

In the list, Button2 starts the selected game, SELECT removes it from the list,
START shows its artwork, and Button1 closes the list. The settings menu offers
the entry only when it is opened from the rom browser, not from inside a running
game. That is also the route for pads without a Button3, such as a NES pad on the
controller port.

The list is stored as plain text in `/recent_SMS.txt` in the SD card root, one
line per game, and can be edited or deleted on a PC. Master System and Game Gear
roms share a single list. A game that is no longer present on the card is
reported as missing when it is started, and can be removed with SELECT. An
unreadable list is treated as empty; no other settings are affected.

On boards without PSRAM, the entry whose rom is currently in flash is marked
`[READY]`.

### Roms already in flash are no longer re-flashed

On boards without PSRAM the rom was written to flash on every launch, including
when the image already in flash was the game being started. The emulator now
detects this case and skips the write, which removes the delay when restarting a
game that was just played. The image is verified before the write is skipped;
anything that does not match is flashed as before.

### SNES controllers on the GPIO controller port

The controller port now reads all 12 buttons of a SNES pad, and the menu maps its
face buttons by name: Button2 selects, Button1 goes back, and X opens the
recently played list, as on USB and Wii Classic pads. Previously a SNES pad was
read as a NES pad, so these buttons were mapped incorrectly. NES pads are
unaffected.

The Controller Test screen now reports the detected pad type, names the buttons
according to that type, and shows the raw data received from the pad on the GPIO
ports.

### PicoNES PCB revision v2.6

The PicoNES PCB design has been updated to v2.6 (`pico_nesPCB_v2.6.zip`),
replacing v2.1 as the current release. It adds through-holes, allowing a Pico to
be mounted on male headers instead of soldered flat, which makes the
[Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2?variant=42092668289107)
usable on this PCB. It also corrects the silkscreen labelling of the D3/D4 pads
on controller port 2, which was reversed on v2.1. Only the labelling differed;
the routing is identical on both revisions and no firmware change is required.

The README now documents all three PCB designs —
[PicoNES, PicoNES Mini and PicoNES Micro](https://github.com/PicoPlus-devel/pico-smsplus#custom-pcbs).

## Fixes

- Fixed the scanline setting being ignored when a game starts. Games started
  without the selected scanline effect and only picked it up after the settings
  menu had been opened and closed. Starting a game now applies the selected
  screen mode, scanline style and aspect ratio immediately. This mainly affected
  boards that boot directly into a game, which is every board without PSRAM.
- Resetting the settings to their defaults no longer leaves an unused internal
  scanline switch at the value held by the settings file.
- Fixed the settings menu discarding its result. A screen opened from the
  settings menu — the recently played list or the controller test — could return
  to the screensaver instead of applying what was selected.
- Reduced stack usage while browsing the rom list.
- Debug builds now report HDMI audio underruns per interval in addition to the
  total counted since boot.

# v0.26 Release notes

This release is mostly about **sound**. Japanese Master System games gain
their proper FM voice, Game Gear games with sampled speech finally sound
right, and the audio path itself has been cleaned up so the emulator no
longer thumps on boot and FM peaks no longer distort.

## What's new

### YM2413 FM sound for Japanese SMS games (RP2350 only in certain board config)

Japanese Master System cartridges that use the YM2413 (OPLL) FM sound
chip — *Phantasy Star*, *Wonder Boy III: The Dragon's Trap*, *Ys*,
*After Burner* and many others — now play with their original FM
instruments instead of the PSG fallback. Built on the vendored
[emu2413](https://github.com/digital-sound-antiques/emu2413) core by
Mitsutaka Okazaki.

FM can be toggled in the settings menu. RP2040 builds are unchanged
(FM is not enabled there for performance reasons).

### Works with pico-bootLoader

There is a new companion project,
[pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader), that lets
one RP2350 board hold several emulators (and a native *Doom* port) at the same
time. Every power-on brings up a menu where you pick which one to run — no more
plugging the board into a PC and copying a `.uf2` over just to switch systems.

This release makes the Master System / Game Gear emulator one of those
selectable entries. When it has been started from the bootloader, the in-game
settings menu gains a **Return to emulator selection** entry so you can hop
straight back to the picker.

Nothing changes if you don't use it: the normal `.uf2` downloads below are
still stand-alone and install exactly as before. The bootloader-ready builds
come with the [pico-bootLoader
release](https://github.com/PicoPlus-devel/pico-bootLoader/releases/latest).

### Game Gear digitized speech fixed

Game Gear games such as *Sonic the Hedgehog 2* stream digitized speech
by rapidly changing PSG channel volume mid-frame. The old once-per-frame
audio renderer collapsed all of those writes into a single sample and
reduced the famous "Segaaaa" intro to a crackle. Audio is now rendered
per scanline (~15.7 kHz effective update rate), so sampled speech and
sound effects come through cleanly.

### Cleaner audio output

- **No more boot thump.** A DC offset that produced a loud pop on
  startup has been removed by a small one-pole high-pass (DC blocker)
  on the DVI/HSTX/I2S audio outputs.
- **Recovered headroom.** With the DC offset gone, the previous safety
  attenuation has been halved, so the audio is noticeably louder
  without clipping.
- **FM peaks no longer distort.** A signed/unsigned bug in the DC
  blocker would wrap loud FM notes into broadband noise; fixed so the
  FM and PSG channels mix cleanly.

### Under the hood

- **Automatic overclock when FM is on (RP2350).** The default clock
  stays at 252 MHz; enabling YM2413 FM (or the existing overclock
  setting) bumps the chip to 378 MHz on HSTX boards and 324 MHz on
  PicoDVI boards to cover the extra DSP work. The HSTX value of
  378 MHz is a multiple of 126 MHz, so the HSTX clock stays on its
  clean path and HDMI audio timing is preserved.
- **128 KB RAM reclaimed on RP2350.** The FM core's largest lookup
  table is now pre-computed at build time and stored in flash instead
  of being built in RAM at startup.
- **Audio frame pacing on RP2040.** A small number of blank frames are
  now pumped out around mode changes to keep audio in lock-step with
  the display.

## Fixes

- Internal settings-visibility table cleaned up so menu entries appear
  on exactly the boards that support them.
- The border overlay now shows up reliably when starting a game.
- **Random crash fixed.** The screen buffer could end up at an address the
  processor doesn't like, which showed up as an occasional lock-up while
  playing. It is now always placed correctly.
- **Steadier overclocking.** Boards running at the higher clock speeds could
  fault a few seconds into a game. The flash memory timing now follows the
  chosen speed instead of being fixed, so those settings stay stable.
- Builds work again with the newest version of Raspberry Pi's `picotool`.

## Credits

Mitsutaka Okazaki for the [emu2413](https://github.com/digital-sound-antiques/emu2413)


# v0.25 Release notes

This release replaces PicoDVI with HSTX on more boards, HSTX now also carries audio over HDMI,
adds smoother on-screen motion, a few new in-game conveniences, and a
handful of fixes that make the emulator more reliable in everyday use.

A huge thank you to [@fliperama86](https://github.com/fliperama86) for the
excellent [pico_hdmi](https://github.com/fliperama86/pico_hdmi) driver that
made the new HDMI output possible, and for all the help along the way.

## What's new

### HSTX Video and sound over HDMI

On the technical side, several RP2350 board configurations have switched
from the **PicoDVI** software-driven video output to **HSTX**, the
RP2350's dedicated High-Speed Serial Transmit hardware (GPIO 12 – 19).
HSTX has been used for video on some boards before, but in this release
it also carries **audio embedded in the HDMI stream** for the first
time — that's the new capability HSTX gains here. (PicoDVI has always
been able to embed audio; HSTX is just catching up on that front while
offloading the work from the CPU to dedicated hardware.)

In practice, on these boards picture and sound now travel together over a
single HDMI cable — no separate audio jack needed:

- Adafruit Fruit Jam
- Murmulator M2

These RP2350 boards have also been switched from PicoDVI to HSTX. (Video and sound):

- [Breadboard build](https://github.com/PicoPlus-devel/pico-infonesPlus?tab=readme-ov-file#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard)
- [PCB build](https://github.com/PicoPlus-devel/pico-infonesPlus?tab=readme-ov-file#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2)
- [Adafruit Metro RP2350](https://github.com/PicoPlus-devel/pico-infonesPlus?tab=readme-ov-file#adafruit-metro-rp2350)

All other boards continue to use PicoDVI and work as before.

### Smoother gameplay

Frame timing now follows the display's own refresh signal, which removes
small stutters and gives the picture a more consistent, smooth feel.

### New options and conveniences

- **Reset the running game** from the in-game menu — no need to power-cycle
  the device to restart.
- **Enter flashing mode from the settings menu**, so you can update the
  firmware without having to unplug the device and hold the BOOTSEL button.
- **Scanline effect for HDMI boards** — turn on the classic CRT scanline
  look from the settings menu when running on an HDMI-capable board.

### Adafruit Fruit Jam

- **Automatic headphone detection.** Plug headphones in and the built-in
  speaker mutes itself; unplug them and the speaker comes back. The old
  manual mute setting and pushbutton-1 mute shortcut have been removed —
  they are no longer needed.

## Fixes

- **Save states work again.** A bug introduced in v0.24 could crash the
  emulator when loading a saved game. This is now fixed. Note: save state
  files created by earlier v0.25 development builds are not compatible
  with this fix and will need to be re-created.
- **Picture-loss recovery.** On the new HSTX output when set to
  video-only (DVI) mode, the monitor could occasionally lose the picture.
  The emulator now detects this and automatically restores the signal
  without needing a restart. (Not observed in full HDMI mode, but the
  same safety net is enabled there too just in case.)
- **Screen cropping fix.** A small visual glitch where part of the game
  picture was being cut off incorrectly has been corrected.

## Credits

Updated to acknowledge new contributors — see the splash screen on
startup.

# v0.24 Release Notes

## Fixes

- Emulator buffers are now allocated dynmically. 
- Pimoroni Pico DV Demo base: Settings are accessible from within the menu again.
- Ending a game will now go back to the menu instead of rebooting the board.

# v0.23 Release Notes

- Implemented savestates [#140](https://github.com/fhoedemakers/pico-infonesPlus/issues/140)
  - Up to 5 manual save state slots per game, accessible via the in-game menu (SELECT + START).
  - In-game quick savestate Save/Restore via (START + DOWN) and (START + UP).
  - Auto Save can be enabled per game, which allows to save the current state when exiting to the menu. When the game is launched, player can choose to restore that state.
  
  When loading a state, the game mostly resumes paused. Press START to continue playing.

- Added support for [Murmulator M1 and M2 boards](https://murmulator.ru). [@javavi](https://github.com/javavi)  [#150](https://github.com/fhoedemakers/pico-infonesPlus/issues/150)
  - M1: RP2040/RP2350 **Note**: Untested
  - M2: RP2350 only   **Note**: Untested
- **Fruit Jam only**: Add volume controls to settings menu. Can also be changed in-game via (START + LEFT/RIGHT). Note that too high volume levels may cause distortion. (Ext speaker, advised 16 db max, internal advised 18 dB max). Latest metadata package includes a sample.wav file to test the volume level.
- Updated SMSPlusMetaData.zip: Added **sample.wav**. This sample will be played when using the Fruit Jam volume control in the settings menu. Note when **/soundrecorder.wav** is found, this file will be played in stead.
- **RP2350 only**: Updated the menu to also list .wav audio files.
- **RP2350 Only**: Added basic wav audio playback from within the menu. Press BUTTON2 or START to play the wav file. Tested with https://lonepeakmusic.itch.io/retro-midi-music-pack-1 The wav file must have the following specs:
  - 16/24 bit PCM wav files only.  (24 bit files are downsampled to 16 bit) 
  - 2ch stereo only.
  - Sample rate supported: 44100.
- **RP2350 with PSRAM only**: Record about 30 seconds of audio by pressing START to pause the game and then START + BUTTON1. Audio is recorded to **/soundrecorder.wav** on the SD-card.

## Fixes

- Fruit Jam audio fixes.
- Settings changed by in-game button combos are saved when exiting to menu.
- DVI audio volume was somewhat too low, fixed. [#146](https://github.com/fhoedemakers/pico-infonesPlus/issues/146)
- Workaround for memory issues on RP2040 boards: When exiting from a game, the board will be rebooted to free up memory.  

# v0.22 Release Notes

- Settings are saved to /settings_sms.dat instead of /settings.dat. This allows to have separate settings files for different emulators (e.g. pico-infonesPlus and pico-peanutGB etc.).
- Added a settings menu.
  - Main menu: press SELECT to open; adjust options without using in-game button combos.
  - In-game: press SELECT+START to open; from here you can also quit from the game.
- Switched to Fatfs R0.16.

## Fixes

- Show correct buttonlabels in menus.
- removed wrappers for f_chdir en f_cwd, fixed in Fatfs R0.16. (there was a long standing issue with f_chdir and f_cwd not working with exFAT formatted SD cards.)


# v0.21 Release Notes

- In-game hotkeys are now consistent with the other emulators. 
- On RP2350 based boards: Themed borders/bezels are shown in-game. For this you need the latest [metadata pack](https://github.com/fhoedemakers/pico-smsplus/releases/latest/download/SMSPlusMetadata.zip) from the releases section. Download and unzip it's contents to the root of the SD card.
- Support for [Retro-bit 8 button Genesis-USB](https://www.retro-bit.com/controllers/genesis/#usb). 

# v0.20 Release Notes

- Added support for [Adafruit Fruit Jam](https://www.adafruit.com/product/6200):  
  - Uses HSTX for video output.  
  - Audio is not supported over HSTX — connect speakers via the **audio jack** or the **4–8 Ω speaker connector**.  
  - Audio is simultaneousy played through speaker and jack. Speaker audio can be muted with **Button 1**.  
  - Controller options:  
    - **USB gamepad** on USB 1.  
    - **Wii Classic controller** via [Adafruit Wii Nunchuck Adapter](https://www.adafruit.com/product/4836) on the STEMMA QT port.  
  - Two-player mode:  
    - Player 1: USB gamepad (USB 1).  
    - Player 2: Wii Classic controller.  
    - Dual USB (USB 1 + USB 2) multiplayer is **not yet supported**.  
  - Scanlines can be toggled with **SELECT + UP**.  
  - NeoPixel leds act as a VU meter. Can be toggled on or of via Button2 on the Fruit Jam, or SELECT + RIGHT on the controller.

- Added support for [Waveshare RP2350-PiZero](https://www.waveshare.com/rp2350-pizero.htm):  
  - Gamepad must be connected via the **PIO USB port**.  
  - The built-in USB port is now dedicated to **power and firmware flashing**, removing the need for a USB-Y cable.  
  - Optional: when you solder the optional PSRAM chip on the board, the emulator will make use of it. Roms will be loaded much faster using PSRAM.

- Added support for Waveshare RP2350-USBA with PCB. More info and build guide at: https://www.instructables.com/PicoNES-RaspberryPi-Pico-Based-NES-Emulator/
- Added support for [Spotpear HDMI](https://spotpear.com/index/product/detail/id/1207.html) board.

- **RP2350 Only** Framebuffer implemented in SRAM. This eliminates the red flicker during slow operations, such as SD card I/O.

- **Cover art and metadata support**:  
  - Download pack [here](https://github.com/fhoedemakers/pico-smsplus/releases/latest/download/SMSPlusMetadata.zip).  
  - Extract the zip contents to the **root of the SD card**.  
  - In the menu:  
    - Highlight a game and press **START** → show cover art and metadata.  
    - Press **SELECT** → show full game description.  
    - Press **B** → return to menu.  
    - Press **START** or **A** → start the game.

- Screensaver
  - Block screensaver, which is shown when no metadata is available, is replaced by static floating image.

Huge thanks to [Gavin Knight](https://github.com/DynaMight1124) for providing the metadata and images as well as testing the different builds!

## Fixes

- Audio improvements.
- misc fixes.

# v0.19 Release Notes
- PSRAM will be used if detected. (RP2350 only, default pin 47). ROMs load from the SD card into PSRAM instead of flash. This speeds up loading because the board no longer has to reboot to copy the ROM from the SD card to flash. Based on https://github.com/AndrewCapon/PicoPlusPsram Boards with PSRAM are the [Adafruit Metro RP2350 with PSRAM](https://www.adafruit.com/product/6267) and [Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2?variant=42092668289107).
- Added -s option to bld.sh to allow an alternative GPIO pin for PSRAM chip select.
- Added support for [Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2?variant=42092668289107). (Uses hardware configuration 2, which is also used for breadboard and PCB). No extra binary needed.
- In some configurations, a second USB port can be added. This port can be used to connect a gamepad. The built-in usb port will be used for power and flashing the firmware. With this there is no need to use a USB-Y cable anymore. For more info, see [pio_usb.md](https://github.com/fhoedemakers/pico-infonesPlus/blob/main/pio_usb.md). You have to build the firmware from source to enable this feature. The pre-built binaries do not support this.
- Enable I2S audio on the Pimoroni Pico DV Demo Base. This allows audio output through external speakers connected to the line-out jack of the Pimoroni Pico DV Demo Base. You can toggle audio output to this jack with SELECT + LEFT. Thanks to [Layer812](https://github.com/Layer812) for testing and providing feedback.
- Added second PCB design for use with Waveshare [RP2040-Zero](https://www.waveshare.com/rp2040-zero.htm) or [RP2350-Zero](https://www.waveshare.com/rp2350-zero.htm) mini development board. The PCB is designed to fit in a 3D-printed case. PCB and Case design by [@DynaMight1124](https://github.com/DynaMight1124).
Based around cheaper but harder to solder components for those that fancy a bigger challenge. It also allows the design to be smaller.
- Added new configuration to BoardConfigs.cmake and bld.sh to support the new configuration for this PCB.

| | |
| ---- | ---- |
| ![NESMiniPCB](https://github.com/user-attachments/assets/64696de1-2896-4a9c-94e9-692f125c55b6) | ![NESMiniCase](https://github.com/user-attachments/assets/a68f31ff-529f-49fb-9ec4-f3512c8e9e38) |


> [!NOTE]
> Some low USB speed devices like keyboards do not work properly when connected to the second USB port. See https://github.com/sekigon-gonnoc/Pico-PIO-USB/issues/18

## Fixes
- Fix crash in my_chdir that may occur on RP2040 boards.

# v0.18 Release Notes

- Save game functionality has been added for [SMS games that support it](https://consolemods.org/wiki/Master_System:List_of_Master_System_Games_with_Save_Batteries). To ensure game data is properly saved to the SD card, **you must return to the menu by pressing Select + Start.**
Save files are stored in the /SAVES directory with a .SAV extension.
When you launch the game again, the corresponding save file will be loaded automatically.


## Fixes
- none

