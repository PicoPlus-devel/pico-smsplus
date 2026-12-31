
# pico-smsplus, A Sega Master System, Game Gear and SG-1000 emulator for RP2040/RP2350 based boards.

This software is a port of [SmsPlus](https://segaretro.org/SMS_Plus), a Sega Master System and Game Gear emulator for RP2040/RP2350 based microcontroller boards like the RaspberryPi Pico and Pico 2. Sound and video are output over HDMI.
Besides HDMI, LCD screens are supported, starting with the [Fruit Jam Touch Deck](#fruit-jam-touch-deck) and the [PicoPocket handhelds](#picopocket-and-picopocket-royale).
Support for the Sega SG-1000 has been added to this port; see [SG-1000 support](#sg-1000-support).
The code for HDMI output is based on [Shuichi Takano's Pico-InfoNes project](https://github.com/shuichitakano/pico-infones) which in turn is based on [PicoDVI](https://github.com/Wren6991/PicoDVI).

Create a FAT32 (recommended. see [#29](https://github.com/PicoPlus-devel/pico-smsplus/issues/29)) or exFAT formatted SD card and copy your Master System (.sms), Game Gear (.gg) and/or SG-1000 (.sg) roms and optional [metadata](#using-metadata) on to it.
You can organize the roms in directories. A menu is displayed on which you can select the rom to play. The last 20 games you started are kept in a [recently played list](#recently-played-games), one button press away in the menu.

Supports two controllers for two player Master System and SG-1000 games. [See "about two player games" below for specifics and limitations](#about-two-player-games) 

Save and load state possible.

Battery backed saves stored on SD for games that support this. 

The SD card can be shown on a computer as a USB drive from the settings menu, so games can be added or removed without taking the card out. See [USB drive mode](#usb-drive-mode).

On the Adafruit Fruit Jam, the [Fruit Jam Touch Deck](#fruit-jam-touch-deck) display can be used instead of a monitor. The emulator also runs on the [PicoPocket and PicoPocket Royale](#picopocket-and-picopocket-royale) handhelds.

See the [releases](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest) page for the supported RP2040/RP2350 boards.

## Screenshots

Boards with an RP2350 have a [graphical menu](#graphical-menu-rp2350), boards with an RP2040 have a text menu.

| RP2040 | RP2350 |
|:--:|:--:|
| <img src="assets/screenshots/list_rp2040.png" width="400" alt="RP2040: the list of games as text, with Alex Kidd in Miracle World selected"> | <img src="assets/screenshots/list_rp2350.png" width="400" alt="RP2350: the list of games, with the box art and details of Alex Kidd in Miracle World beside it"> |
| Game list | Game list with box art |
| <img src="assets/screenshots/settings_rp2040.png" width="400" alt="RP2040: the settings menu during a game"> | <img src="assets/screenshots/settings_rp2350.png" width="400" alt="RP2350: the settings menu over a running game"> |
| Settings during a game | Settings over the running game |
| <img src="assets/screenshots/splash_rp2040.png" width="400" alt="RP2040: the splash screen with the credits"> | <img src="assets/screenshots/splash_rp2350.png" width="400" alt="RP2350: the splash screen, with a game playing on a television"> |
| Splash screen | Splash screen |

***

## Getting started

1. **Choose a configuration.** [Possible configurations](#possible-configurations) lists the supported boards, with the file name for each and a link to its setup instructions.
2. **Flash the emulator.** Download the `.uf2` for your configuration from the [Releases](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest) page; the table at the end of that page gives the file name for each board. Hold BOOTSEL, connect the board over USB, and copy the `.uf2` onto the `RP2350` drive that appears; on an RP2040 board, the drive is named `RPI-RP2`.
3. **Prepare the SD card.** Format a microSD card as FAT32 (recommended) or exFAT and copy the games (`.sms`, `.gg`, `.sg`) to `/roms/SMS`. Subfolders are supported. The games are not part of this project, and holding the rights to them is the user's responsibility.
4. **Add metadata (optional).** The metadata pack adds box art and information about the games; see [Using metadata](#using-metadata).
5. **Play.** Insert the card, connect a controller and power on the board. In the menu, **UP** and **DOWN** choose a game, **A** starts it, **START** shows information about it, and **SELECT** opens the settings menu. During a game, **SELECT** + **START** opens the settings menu, which also has the entry to quit the game. Quit the game before switching off the board: saves are written to the SD card at that moment.

***

## Video
Click on image below to see a demo video.

[![Video](https://img.youtube.com/vi/__E8h2Ay3g8/0.jpg)](https://www.youtube.com/watch?v=__E8h2Ay3g8)

***
## RP2040 notes

**The emulator works very well on the Pico 2/RP2350. On the Pico/RP2040, some games may not run at full speed or at all.**

>[!WARNING] 
> On Pico/RP2040 with HDMI, the picture can turn black for a moment, for example when a game starts or when the settings menu is opened. Some games may show this more often. If you are sensitive for this, or experience health issues while playing those games, please stop playing immediately.

***

## SG-1000 Support

Sega SG-1000 cartridge images with the `.sg` file extension can be played. The extension must be written in lowercase: files ending in `.SG` are listed in the menu, but are started as Master System roms and must be renamed first.

- The RAM expansion used by several Taiwanese releases (for example Knightmare and TwinBee) and the extra cartridge RAM of titles such as The Castle are detected automatically.
- Save states are supported. SG-1000 cartridges have no battery-backed saves.
- The SG-1000 has a fixed palette and no FM sound; the YM2413 FM setting has no effect for these games.
- The [metadata pack](#using-metadata) contains box art, game information and themed bezels for SG-1000 games.

***

## Save Game Support for SMS Games

[For Sega Master System (SMS) games that support it](https://consolemods.org/wiki/Master_System:List_of_Master_System_Games_with_Save_Batteries), progress can be saved to SD card.

### How It Works

- **Saving**: To ensure game data is written to the SD card, you must return to the main menu by pressing **Select + Start**.
- **Save Location**: Save files are stored in the `/SAVES` directory with a `.SAV` extension.
- **Auto-Loading**: When you start a game, its corresponding `.SAV` file will be loaded automatically (if available).

>[!NOTE]
>Make sure to return to the menu before powering off, or the save data may be lost.

***

## YM2413 FM sound

A number of Japanese Master System games can use the **YM2413 (OPLL) FM sound chip**, an add-on that was sold with the Japanese Mark III and built into the Japanese Master System. On those games the FM chip replaces the standard PSG soundtrack with a much richer one. Games that support it include:

- *Phantasy Star* (Japanese release)
- *Wonder Boy III: The Dragon's Trap*
- *Ys*
- *After Burner*

and a number of others. Games that do not support FM are unaffected by the setting — they never address the chip and sound exactly the same either way.

FM emulation is **off by default**. Turn it on with the **YM2413 FM** entry in the [settings menu](#settings-menu).

> [!IMPORTANT]
> Enabling YM2413 FM raises the processor clock from 252 MHz to **384 MHz** to cover the extra work of emulating the chip. The board reboots to apply the new clock, and reboots again when the setting is turned back off. For that reason it is worth leaving off unless you are actually playing a game that uses FM.

The setting is only present on **HSTX-based RP2350 configurations**, which is where the emulator has the headroom for it:

| Board / configuration | Binary |
|:--|:--|
| Breadboard or [PicoNES PCB](#picones-pcb) with a Pico 2 / Pico 2 W / Pimoroni Pico Plus 2 | `picosmsPlus_AdafruitDVISD_pico2_arm.uf2`, `picosmsPlus_AdafruitDVISD_pico2_w_arm.uf2` |
| Adafruit Metro RP2350 | `picosmsPlus_AdafruitMetroRP2350_arm.uf2` |
| Adafruit Fruit Jam | `picosmsPlus_AdafruitFruitJam_arm_piousb.uf2` |
| Adafruit Fruit Jam with the [Fruit Jam Touch Deck](#fruit-jam-touch-deck) | `picosmsPlus_AdafruitFruitJamTouchDeck_arm_piousb.uf2` |
| Murmulator M2 | `picosmsPlus_MurmulatorM2_arm.uf2` |
| Olimex RP2040-PICO-PC with a Pico 2 | `picosmsPlus_OlimexPicoPC_arm.uf2` |
| Pico Computer 3 | `picosmsPlus_PicoComputer3_arm.uf2` |
| PCB for the Waveshare RP2350-PiZero | `picosmsPlus_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2` |
| [PicoPocket and PicoPocket Royale](#picopocket-and-picopocket-royale) with a Pico 2 | `picosmsPlus_PicoPocket_arm.uf2` |

On every other configuration — all RP2040 boards, and the RP2350 boards that use the PicoDVI video driver instead of HSTX — the entry does not appear in the settings menu and those games fall back to their PSG soundtrack.

***

## System requirements and setup - What do you need?

The binary specific for your config can be downloaded from the [releases](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest) page.

You need a FAT32 or exFAT formatted SD card to put your .sms, .gg and .sg roms on, preferably in /roms/SMS (subdirectory organization is supported). It is highly recommended to use FAT32, see https://github.com/PicoPlus-devel/pico-smsplus/issues/29

>[!NOTE]
> For detailed instructions how to setup specific configurations, see the [Pico-InfonesPlus sister project](https://github.com/PicoPlus-devel/pico-infonesPlus).

### Possible configurations

The binaries are on the [Releases](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest) page.

| Configuration | Binary | Setup |
| --- | --- | --- |
| Adafruit Fruit Jam | `picosmsPlus_AdafruitFruitJam_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#adafruit-fruit-jam) |
| Adafruit Fruit Jam with the Fruit Jam Touch Deck 2.8" | `picosmsPlus_AdafruitFruitJamTouchDeck_arm_piousb.uf2` | [Fruit Jam Touch Deck](#fruit-jam-touch-deck) |
| Adafruit Metro RP2350 | `picosmsPlus_AdafruitMetroRP2350_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#adafruit-metro-rp2350) |
| Adafruit DVI Breakout and microSD breakout on a breadboard, or the [PicoNES PCB](#picones-pcb), with a Raspberry Pi Pico 2 or Pimoroni Pico Plus 2 | `picosmsPlus_AdafruitDVISD_pico2_arm.uf2` | [Breadboard](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard), [PCB](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2) |
| Adafruit DVI Breakout and microSD breakout on a breadboard, or the [PicoNES PCB](#picones-pcb), with a Raspberry Pi Pico 2 W | `picosmsPlus_AdafruitDVISD_pico2_w_arm.uf2` | [Breadboard](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard), [PCB](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2) |
| Adafruit DVI Breakout and microSD breakout on a breadboard, or the [PicoNES PCB](#picones-pcb), with a Raspberry Pi Pico | `picosmsPlus_AdafruitDVISD_pico_arm.uf2` | [Breadboard](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard), [PCB](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2) |
| Adafruit DVI Breakout and microSD breakout on a breadboard, or the [PicoNES PCB](#picones-pcb), with a Raspberry Pi Pico W | `picosmsPlus_AdafruitDVISD_pico_w_arm.uf2` | [Breadboard](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-with-adafruit-hardware-and-breadboard), [PCB](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-raspberry-pi-pico-or-pico-2-and-pimoroni-pico-plus-2) |
| Pimoroni Pico DV Demo Base with a Raspberry Pi Pico 2, Pico 2 W or Pimoroni Pico Plus 2 | `picosmsPlus_PimoroniDVI_pico2_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-for-pimoroni-pico-dv-demo-base) |
| Pimoroni Pico DV Demo Base with a Raspberry Pi Pico or Pico W | `picosmsPlus_PimoroniDVI_pico_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#raspberry-pi-pico-or-pico-2-setup-for-pimoroni-pico-dv-demo-base) |
| Adafruit Feather RP2040 with DVI Output Port and a microSD reader | `picosmsPlus_AdafruitFeatherDVI_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#adafruit-feather-rp2040-with-dvi-hdmi-output-port-setup) |
| Waveshare RP2350-PiZero | `picosmsPlus_WaveShareRP2350PiZero_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#waveshare-rp2040rp2350-pizero-development-board) |
| PCB for the Waveshare RP2350-PiZero, designed by Liu Szuping | `picosmsPlus_WaveShareRP2350PiZeroLiuPCB_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) |
| Waveshare RP2040-PiZero | `picosmsPlus_WaveShareRP2040PiZero_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#waveshare-rp2040rp2350-pizero-development-board) |
| Waveshare RP2350-Zero on the [PicoNES Mini PCB](#picones-mini-pcb) | `picosmsPlus_WaveShareRP2350ZeroWithPCB_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2040rp2350-zero) |
| Waveshare RP2040-Zero on the [PicoNES Mini PCB](#picones-mini-pcb) | `picosmsPlus_WaveShareRP2040ZeroWithPCB_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2040rp2350-zero) |
| Waveshare RP2350-USB-A on the [PicoNES Micro PCB](#picones-micro-pcb) | `picosmsPlus_WaveShare2350USBA_arm_piousb.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-usb-a) |
| PicoPocket and PicoPocket Royale handhelds with a Raspberry Pi Pico 2 | `picosmsPlus_PicoPocket_arm.uf2` | [PicoPocket](#picopocket-and-picopocket-royale) |
| PicoPocket and PicoPocket Royale handhelds with a Raspberry Pi Pico | `picosmsPlus_PicoPocketRP2040_arm.uf2` | [PicoPocket](#picopocket-and-picopocket-royale) |
| Olimex RP2040-PICO-PC with a Raspberry Pi Pico 2 | `picosmsPlus_OlimexPicoPC_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#olimex-rp2040-pico-pc) |
| Pico Computer 3 | `picosmsPlus_PicoComputer3_arm.uf2` | [Setup](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3) |
| SpotPear HDMI with a Raspberry Pi Pico 2 or Pico 2 W | `picosmsPlus_SpotpearHDMI_pico2_arm.uf2` | [Spotpear](https://spotpear.com/index/product/detail/id/1207.html) |
| SpotPear HDMI with a Raspberry Pi Pico | `picosmsPlus_SpotpearHDMI_pico_arm.uf2` | [Spotpear](https://spotpear.com/index/product/detail/id/1207.html) |
| Murmulator M1 with a Raspberry Pi Pico 2 or Pico 2 W | `picosmsPlus_MurmulatorM1_pico2_arm.uf2` | [murmulator.ru](https://murmulator.ru) |
| Murmulator M1 with a Raspberry Pi Pico | `picosmsPlus_MurmulatorM1_pico_arm.uf2` | [murmulator.ru](https://murmulator.ru) |
| Murmulator M2 | `picosmsPlus_MurmulatorM2_arm.uf2` | [murmulator.ru](https://murmulator.ru) |

*** 

## For Raspberry Pi Pico / Pico W / Pico 2

- Raspberry Pi Pico and [Pimoroni Pico DV Demo Base](https://shop.pimoroni.com/products/pimoroni-pico-dv-demo-base?variant=39494203998291)
- [PicoNES custom printed circuit board](#picones-pcb)
- Breadboard with components.

*** 

## Other RP2040 based boards

These boards already contain an RP2040 cpu, a separate Raspberry Pi Pico is not needed.

- [Adafruit Feather RP2040 with DVI Output](https://www.adafruit.com/product/5710) and [FeatherWing - RTC + SD](https://www.adafruit.com/product/2922).
- [Waveshare RP2040-PiZero Development Board](https://www.waveshare.com/rp2040-pizero.htm)

## Other RP2350 based boards


- [Adafruit Fruit Jam](https://www.adafruit.com/product/6200), also with the [Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) display instead of a monitor. See [Fruit Jam Touch Deck](#fruit-jam-touch-deck).
- The [PicoPocket](https://github.com/Megazoids-Hut/PicoPocket) and [PicoPocket Royale](https://github.com/Megazoids-Hut/PicoPocket-Royale) handhelds, with a Raspberry Pi Pico 2 or a Raspberry Pi Pico. See [PicoPocket and PicoPocket Royale](#picopocket-and-picopocket-royale).
- [Adafruit Metro RP2350](https://www.adafruit.com/product/6003) or [Adafruit Metro RP2350 with PSRAM](https://www.adafruit.com/product/6267)
- [Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2?variant=42092668289107)
  Use the breadboard config, the Pimoroni Pico DV Demo base, or the [PicoNES PCB](#picones-pcb) v2.6 or v2.8 — these designs have through-holes, so the board can be plugged in on male headers instead of lying flat against the PCB, which the SP/CE connector on its back prevents.
  The PSRAM on the board is used instead of flash to load the roms from SD.
- [Waveshare RP2350-PiZero](https://www.waveshare.com/rp2350-pizero.htm)
- [Waveshare RP2350-Zero](https://www.waveshare.com/rp2350-zero.htm) and [Waveshare RP2350-USB-A](https://www.waveshare.com/rp2350-usba.htm), each on their own PCB — see [Custom PCBs](#custom-pcbs).
- [Olimex RP2040-PICO-PC](https://www.olimex.com/Products/MicroPython/PICO/RP2040-PICO-PC/) with a Raspberry Pi Pico 2. Sound plays through HDMI and the audio jack at the same time, and a NES or SNES controller can be connected to the UEXT connector. See [Olimex RP2040-PICO-PC](https://github.com/PicoPlus-devel/pico-infonesPlus#olimex-rp2040-pico-pc). There is no Pico 2 W binary.
- [Pico Computer 3](https://github.com/UKTailwind/Pico-Computer-3). The PSRAM on the board is used instead of flash to load the roms from SD. Up to two NES or SNES controllers and a Wii Classic controller can be connected to the I/O header. See [Pico Computer 3](https://github.com/PicoPlus-devel/pico-infonesPlus#pico-computer-3). Support for this board is new, and its pin assignment may still change.
- [PCB for the Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero), designed by Liu Szuping ([szuping](https://github.com/szuping)), with HDMI, an audio jack, NES and SNES controller ports and a socket for an ESP32 module running [BlueRetro](https://github.com/darthcloud/blueretro) for Bluetooth controllers. Sound plays through HDMI, or through the audio jack with *External Audio* in the settings menu. PSRAM is optional and has to be soldered onto the RP2350-PiZero. The PCB design is not yet available.

## Fruit Jam Touch Deck

<img src="assets/TouchDeck.jpg" width="400" alt="The Fruit Jam Touch Deck 2.8-inch display (Rev A) on a Fruit Jam">

The [Adafruit Fruit Jam Touch Deck 2.8"](https://www.adafruit.com/product/6562) is a 320x240 display that plugs onto the Fruit Jam and is used instead of a monitor. There is no HDMI output. Flash `picosmsPlus_AdafruitFruitJamTouchDeck_arm_piousb.uf2` instead of the Fruit Jam binary.

- Games start at **Fit**, where HDMI boards start at Normal. **Game Gear size** and **Master System size** set the size as on HDMI, scaled to the smaller display: Game Gear **Normal** shows the game at its original size with the border around it, **3x** at 1.5 times its size and **Fit** at the full height of the display; Master System **Normal** shows it at its original size and **Fit** fills the whole display. **DEFAULT** in the settings menu selects Fit. A size once chosen is saved on the SD card and also applies when the card is used in an HDMI board. Beside an enlarged Game Gear game the display shows a narrow bezel: the artwork of the game's own bezel, or the front of a Game Gear. The frame rate is then shown in the top left corner of the game picture.
- Screen Mode, Scanline Type, Display Mode, External Audio and Overscan fix in menu are not offered: the display has no scanlines and no overscan, and sound always comes from the speaker or the headphone jack of the Fruit Jam.
- The touch screen and the buttons of the Touch Deck are not used.
- The USB-C port of the Fruit Jam appears on a computer as a serial port that carries the emulator's log messages, and in [USB drive mode](#usb-drive-mode) also as a drive.

## PicoPocket and PicoPocket Royale

| PicoPocket | PicoPocket Royale |
|:--|:--|
| <img src="assets/PicoPocket.jpg" height="320" alt="A PicoPocket handheld"> | <img src="assets/PicoPocketRoyale.jpg" height="320" alt="A PicoPocket Royale with the pico-infonesPlus menu on its display"> |
| Photo: [Megazoid](https://github.com/Megazoids-Hut) | Photo: [Gavin Knight](https://github.com/DynaMight1124) |

The [PicoPocket](https://github.com/Megazoids-Hut/PicoPocket) and the [PicoPocket Royale](https://github.com/Megazoids-Hut/PicoPocket-Royale) are handhelds by Megazoid's Hut, built around a Raspberry Pi Pico or Pico 2, with a 320x240 display, a D-pad, four buttons, a speaker and a microSD card slot. The PicoPocket is also described on [Hackster.io](https://www.hackster.io/megazoid/picopocket-cb00f7). The file depends on the board inside the handheld, not on the model: `picosmsPlus_PicoPocket_arm.uf2` for a Pico 2 (RP2350), or `picosmsPlus_PicoPocketRP2040_arm.uf2` for a Pico (RP2040).

- **Buttons:** B is button 1 and A is button 2. X (top left) is SELECT (the Pause button of the Master System) and Y (top right) is START (the Start button of the Game Gear), so X + Y opens the settings menu.
- **Colors:** the display of the PicoPocket (2 inch) needs its colors inverted, the display of the PicoPocket Royale (2.8 inch) does not. Colors are not inverted by default. If the picture looks like a photographic negative, set **Invert Colors** in the settings menu to ON. The choice is stored in `/lcd.txt` on the SD card and applies to every emulator and to [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader). The file can also be written on a computer: the line `INVERT=1` inverts the colors, `INVERT=0` does not.
- **Picture size:** **Game Gear size** and **Master System size** work as on the [Fruit Jam Touch Deck](#fruit-jam-touch-deck).
- **Sound:** through the speaker, and on the PicoPocket Royale also through the headphone jack. *Volume* in the settings menu, or START + LEFT/RIGHT during a game, sets the level.
- **No PSRAM:** games are copied from the SD card into flash memory before they start.

Support for these handhelds was contributed by Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)).


***

# Custom PCBs

Four community PCB designs turn a supported board and its breakouts into a small console. Nothing changes in the firmware: flash the binary for that configuration. Parts lists, ordering instructions, assembly notes, the pin assignment, the 3D-printed cases and the older design versions are described in the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md). The Gerber files are attached to every [release](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest) of this project.

| Design | Picture | Controller ports | Board it carries | Build | Designed by |
| --- | --- | --- | --- | --- | --- |
| [PicoNES v2.6](#picones-pcb) | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.6_assembled.jpg" width="240" alt="PicoNES v2.6 with a Pimoroni Pico Plus 2"><br><sub>See note</sub> | 2 × NES | Pico 2, Pico 2 W, Pimoroni Pico Plus 2, Pico or Pico W | `-c2` | [John Edgar Park](https://twitter.com/johnedgarpark) |
| [PicoNES v2.8](#picones-pcb) | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.8s_assembled.jpg" width="240" alt="PicoNES v2.8 with SNES controller ports"><br><sub>See note</sub> | 2 × SNES | Pico 2, Pico 2 W, Pimoroni Pico Plus 2, Pico or Pico W | `-c2` | [John Edgar Park](https://twitter.com/johnedgarpark) |
| [PicoNES Mini](#picones-mini-pcb) | <img src="https://github.com/user-attachments/assets/13933b1d-af00-402e-a0a0-8456de4a82da" width="240" alt="PicoNES Mini"> | 2 × NES | Waveshare RP2350-Zero or RP2040-Zero | `-c6` | [Gavin Knight](https://github.com/DynaMight1124) |
| [PicoNES Micro](#picones-micro-pcb) | <img src="https://github.com/user-attachments/assets/59c8a31b-dc3e-47b0-8ffb-89e1eab2a75b" width="240" alt="PicoNES Micro"> | None, USB controller only | Waveshare RP2350-USB-A | `-c9` | [Gavin Knight](https://github.com/DynaMight1124) |

> [!NOTE]
> The PicoNES v2.6 and v2.8 are shown with a Pimoroni Pico Plus 2. A Raspberry Pi Pico, Pico W, Pico 2 or Pico 2 W can also be fitted.

A fifth design, the [PCB for the Waveshare RP2350-PiZero](https://github.com/PicoPlus-devel/pico-infonesPlus#pcb-with-waveshare-rp2350-pizero) by Liu Szuping, is supported by the emulator, but the design is not yet available.

| <img src="assets/WaveShareRP2350PiZeroLiuPCB_top.jpg" width="380" alt="The PCB seen from above, with the RP2350-PiZero, the ESP32 module, two NES and two SNES controller ports"> | <img src="assets/WaveShareRP2350PiZeroLiuPCB_inuse.jpg" width="380" alt="The PCB in use, with a DualShock 4 controller"> |
|:--:|:--:|
| <img src="assets/WaveShareRP2350PiZeroLiuPCB_side.jpg" width="380" alt="The PCB seen from the side"> | <img src="assets/WaveShareRP2350PiZeroLiuPCB_front.jpg" width="380" alt="The front of the PCB, with its HDMI port below the RP2350-PiZero"> |

The PicoNES and PicoNES Mini both have two controller ports, so [two player Master System games](#about-two-player-games) work on them; the PicoNES Micro is a single-controller design.

> [!NOTE]
> Sellers on AliExpress have copied the PicoNES design and sell ready-made boards. For questions about those, contact the seller.

## PicoNES PCB

The PicoNES PCB carries the microcontroller board, the DVI and microSD breakouts and two controller ports. It comes in two versions, which differ only in the controller ports: **v2.6** with NES controller ports and **v2.8** with SNES controller ports.

A Pico 2, Pico 2 W, Pico or Pico W can be soldered flat onto the PCB or mounted on male pin headers. A [Pimoroni Pico Plus 2](https://shop.pimoroni.com/products/pimoroni-pico-plus-2?variant=42092668289107) must be mounted on pin headers, because the SP/CE connector on its back prevents it from lying flat. Optional female socket headers, soldered into the PCB, let the board be plugged in and swapped without desoldering. An original RP2040 Pico works, but see [RP2040 notes](#rp2040-notes) for what it gives up.

Controllers on the two GPIO controller ports:

- **v2.8:** original SNES controllers plug in directly.
- **v2.6:** NES controllers plug in directly. A plain NES controller has no Button3, so it cannot open the [recently played list](#recently-played-games) directly; use the settings menu entry instead. A SNES controller works as well and is the better choice, but needs a [SNES-to-NES adapter cable](https://nl.aliexpress.com/item/1005007923169070.html) or [one you make yourself](http://www.neshq.com/hardmods/snes_to_nes_controller.txt), one per port.

Populate both ports to play [two player Master System games](#about-two-player-games).

The parts lists and assembly notes are in the PCB README: [PicoNES v2.6](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-v26-nes-controller-ports) and [PicoNES v2.8](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-v28-snes-controller-ports).

| NES controller ports (v2.6) | SNES controller ports (v2.8) |
| --------------------------- | ---------------------------- |
| <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.6_assembled.jpg" width="400" alt="PicoNES v2.6 with NES controller ports"> | <img src="https://raw.githubusercontent.com/PicoPlus-devel/pico_shared/main/PCB/images/picones_v2.8s_assembled.jpg" width="400" alt="PicoNES v2.8 with SNES controller ports"> |

### Which binary to flash

- Pico 2 **and** Pimoroni Pico Plus 2 — `picosmsPlus_AdafruitDVISD_pico2_arm.uf2`
- Pico 2 W — `picosmsPlus_AdafruitDVISD_pico2_w_arm.uf2`
- Original Pico — `picosmsPlus_AdafruitDVISD_pico_arm.uf2`
- Pico W — `picosmsPlus_AdafruitDVISD_pico_w_arm.uf2`

The Pimoroni Pico Plus 2 needs no separate build. The emulator reads the real flash size from the chip at boot and detects PSRAM at runtime, so the same `pico2` image adapts to whichever board is plugged in.

### What the Pimoroni Pico Plus 2 adds

The Pimoroni Pico Plus 2 brings 8 MB of PSRAM and 16 MB of flash. The PSRAM is what you notice: roms are loaded into it and a game starts the moment you select it, instead of after the wait a plain Pico 2 needs to write the rom to its flash.

### 3D printed case

Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)) designed an NES-like case for the v2.6 PCB: [thingiverse.com/thing:6689537](https://www.thingiverse.com/thing:6689537). It does not fit the v2.8 PCB. Two top covers are available, one with a button that presses the BOOTSEL button for firmware updates and one without. All parts are shown in the [PCB README](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#3d-printed-case). For questions about the case, please contact the designer on the Thingiverse page.

> [!IMPORTANT]
> If the Pico is mounted with male headers, download the **latest** top cover. Headers raise the Pico, and only the newest cover leaves room for the USB cable — the older ones assume a Pico soldered flat onto the PCB.

| Top cover | Base |
| --------- | ---- |
| <img src="https://github.com/user-attachments/assets/c6205db3-580e-41e9-83e4-66c9534c6519" width="380" alt="Top cover"> | <img src="https://github.com/user-attachments/assets/256bbd1b-b6db-485d-a59c-fd22fd017887" width="380" alt="Base with the PCB fitted"> |

## PicoNES Mini PCB

The PicoNES Mini, by Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)), is a smaller PCB for a Waveshare RP2350-Zero or RP2040-Zero, with two NES controller ports. It uses cheaper components that are harder to solder, and is recommended only for builders with good soldering skills.

Flash `picosmsPlus_WaveShareRP2350ZeroWithPCB_arm.uf2` for the RP2350-Zero, or `picosmsPlus_WaveShareRP2040ZeroWithPCB_arm.uf2` for the RP2040-Zero. The RP2350-Zero is the better choice — see [RP2040 notes](#rp2040-notes).

The parts list and build instructions are in the [Instructables guide, step 1](https://www.instructables.com/PicoNES-RaspberryPi-Pico-Based-NES-Emulator/#step1). See also [PicoNES Mini](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-mini-waveshare-rp2040-zero--rp2350-zero) in the PCB README. The 3D-printed case is available on [Thingiverse](https://www.thingiverse.com/thing:7041536).

<img src="https://github.com/user-attachments/assets/732384bd-062d-43ca-97cb-a16a39607c41" width="480" alt="PicoNES Mini in its 3D-printed case">

## PicoNES Micro PCB

The PicoNES Micro, by Gavin Knight ([DynaMight1124](https://github.com/DynaMight1124)), is a very small PCB for the Waveshare RP2350-USB-A, for one player with a USB controller. It uses 0603-size SMD components and requires micro-soldering skills.

Flash `picosmsPlus_WaveShare2350USBA_arm_piousb.uf2`. The game controller plugs into the USB-A port; the USB-C port is for power and for flashing the firmware. There are no controller ports on this design, so [two player Master System games](#about-two-player-games) cannot be played on it — the driver recognises only one USB controller.

The parts list, build instructions and case are in the [Instructables guide, steps 2 and 3](https://www.instructables.com/PicoNES-RaspberryPi-Pico-Based-NES-Emulator/#step2). See also [PicoNES Micro](https://github.com/PicoPlus-devel/pico_shared/blob/main/PCB/README.md#picones-micro-waveshare-rp2350-usb-a) in the PCB README.

<img src="https://github.com/user-attachments/assets/1d6051f2-1393-40e1-aad0-e39ffb7717a0" width="480" alt="PicoNES Micro in its 3D-printed case">

***

## Supported USB controllers
The following controllers are supported.

- BUFFALO BGC-FC801
- SONY DUALSHOCK 4
- SONY DualSense
- Xinput type controllers (Xbox)
- [Retro-bit 8 button Genesis-USB](https://www.retro-bit.com/controllers/genesis/#usb). 
- and more...

Also original NES and WII-classic controllers are supported in some configurations. 

See the [Pico-InfonesPlus sister project](https://github.com/PicoPlus-devel/pico-infonesPlus?tab=readme-ov-file#gamecontroller-support) for more info.

***

## About two player games

The emulator supports two player games using two NES controllers or an USB gamecontroller and a NES controller.

> [!NOTE]
> You cannot use two USB controllers for two player games.
> At the moment only one USB controller is recognized by the driver. In this case the USB controller is always player 1. Player 2 must be a NES controller.


| | Player 1 | Player 2 |
| --- | -------- | -------- |
| USB controller connected | USB | NES port 1 or NES port 2 |
| No usb controller connected | NES port 1| NES port 2 |

***

# Gamepad and keyboard usage
Below the button mapping for different controllers. You can also use a USB-keyboard.
|     | (S)NES | Genesis | XInput | Dual Shock/Sense | Wii Classic |
| --- | ------ | ------- | ------ | ---------------- | ----------- |
| Button1 | B (*) |    A    |   A    |    X             |   B         |
| Button2 | A  |    B    |   B    |   Circle         |   A         |
| Button3 | X (SNES only) | C | Y | Triangle    |   X         |
| Select  | select | Mode or C | Select | Select     |   Select    |

(*) On SNES USB-controller press Y once to activate the B-button.

In a game, Button1 is the Master System's button 1 and Button2 its button 2. With the **Button Layout** setting set to **SNES**, the left and the bottom button are used instead (SNES Y and B). See [Settings menu](#settings-menu).

Button3 is a menu-only button — it opens the [recently played list](#recently-played-games) and does nothing in a game, so the Master System's two buttons are unaffected.

> [!NOTE]
> An original NES controller has no Button3. Everything reachable with it can also be reached from the settings menu.

## In menu
Gamepad buttons:
- UP/DOWN: Next/previous item in the menu.
- LEFT/RIGHT: next/previous page.
- Button2 : Open folder/flash and start game.
- Button1 : Back to parent folder.
- Button3 : Open the [recently played list](#recently-played-games).
- START: Show metadata and box art (when available). 
- SELECT: Opens the settings menu. Here you can change settings like screen mode, scanlines, framerate display, the colors of the menu and other board specific settings. Settings can also be changed in-game by pressing some button combinations as explained below. The settings menu can also be opened in-game. See [Settings menu](#settings-menu) below for the full list.

### Graphical menu (RP2350)

![The graphical menu: list of games, game information, settings during a game and splash screen](assets/screenshots/menu.png)

On RP2350 boards the menu is graphical. RP2040 boards have a text menu with the same functions and the same buttons.

- The list shows the box art and details of the selected game. This requires the [metadata pack](#using-metadata); without it a QR code with the download link of the pack is shown. With **Box art in list** in the [settings menu](#settings-menu) turned off, the list uses the full width of the screen; START still shows the game information.
- The settings, the screens opened from them, the save states and messages open in a panel. During a game, the game remains visible around and through the panel.
- Changed settings are saved when the settings are closed, also when that is done with an entry such as *Quit game*. **UNDO** takes back the changes made since the settings were opened, and **DEFAULT** restores the default values; SELECT goes to these two buttons. A change that restarts the board asks for confirmation first.
- The colors are selected with **Theme** in the settings menu: *Dark*, *Light* or *NES grey*. RP2040 boards have *Menu Font Color* and *Menu Font Back Color* instead.
- The picture of the splash screen shows games playing on the television and the Game Gear: the title screens and a few seconds of the games, repeated for as long as the splash screen is shown.
- A short tune is played with the splash screen, and the line under the title ends in a firework on its last chord. After that the title changes color. The menu then opens as a circle from the firework. On HDMI and DVI the tune starts 4 seconds after the video signal, because a monitor needs a few seconds before it shows a picture. Any button closes the splash screen and ends the tune. The tune can be turned off with **Startup tune** in the settings menu.
- With **Button clicks** in the settings menu, a short click is heard when a button is pressed in the menu. It is off by default.

## Recently played games

The menu keeps a list of the **last 20 games you started**, most recent first. Open it with **Button3** in the menu, or with the **Recently played** entry at the top of the [settings menu](#settings-menu). That entry is only there when the settings menu is opened from the menu — a game cannot be started from inside a running game.

> [!NOTE]
> On an original 3-button Genesis Mini controller, C acts as SELECT and opens the settings menu instead. Take the **Recently played** entry there.

In the list:

| Button | Action |
| ------ | ------ |
| UP/DOWN | Select a game. |
| Button2 | Start the highlighted game. |
| Button1 | Close the list and return to the menu. |
| SELECT | Remove the highlighted game from the list. Asks for confirmation first. This only removes the entry, the rom on the SD card is left alone. |
| START | Show [metadata](#using-metadata) and box art (when available). |

Games are added to the list automatically when you start them, so nothing has to be enabled. Starting a game that is already in the list moves it back to the top. The list closes by itself after a minute without input.

The list is kept in **`/recent_SMS.txt`** in the root of the SD card, as plain text with one game per line. Master System, Game Gear and SG-1000 roms share the one list. It survives a reboot and can be read, edited or deleted on a PC. Deleting the file simply empties the list, and a damaged file is treated as an empty list — unlike the settings file, nothing else is reset. Each emulator running under [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader) keeps its own list.

If a game was moved, renamed or deleted on the SD card in the meantime, the list says so instead of starting it. Use SELECT to remove such an entry.

On boards **without** PSRAM, one entry can be tagged **[READY]**. That is the game whose rom is currently written to flash, which is the one that starts without waiting for the flashing step.

## Settings menu

The settings menu is opened with SELECT from the main menu, or with SELECT + START while a game is running. Not every entry is available on every board or in every situation.

| Setting | Description |
| ------- | ----------- |
| Recently played | Open the list of the [last 20 games you started](#recently-played-games) and restart one of them. Menu only, not available in-game. |
| Quit game | Leave the game and return to the SD card menu. Battery-backed save RAM is written to the SD card here. In-game only. |
| Reset game | Reset the running game. In-game only. |
| Return to boot loader | Go back to the emulator picker. Only present when running under [pico-bootLoader](https://github.com/PicoPlus-devel/pico-bootLoader). |
| Save/Load State | Manage save states. In-game only. |
| Screen Mode | Cycle the screen modes, with or without scanlines. RP2040 boards also offer the 8:7 pixel aspect ratio modes; RP2350 boards only the 1:1 modes. |
| Scanline Type | Simple or LCD style scanlines. HSTX boards only. |
| Framerate Overlay | Show the frames per second on screen. |
| Display Mode | HDMI or DVI output. HSTX boards only. |
| External Audio | Route audio to the I2S/line-out output instead of HDMI. Only on boards with such an output, for example the Pimoroni Pico DV Demo Base, the Fruit Jam and the Murmulator. Selecting DVI as Display Mode enables this automatically, because DVI carries no audio. |
| Border | What is shown around the game: the bezel of the game from the [metadata pack](#using-metadata) (Game-Specific), a drawing of the Game Gear (Game Gear Console, for Game Gear games only) or nothing (Off). RP2350 boards only. |
| Theme | Colors of the [graphical menu](#graphical-menu-rp2350): Dark, Light or NES grey. RP2350 boards only. |
| Box art in list | Show the box art and details of the selected game beside the list. When turned off, the list uses the full width of the screen. On by default. RP2350 boards only, not available in-game. |
| Startup tune | Play a short tune with the splash screen. On by default. RP2350 boards only. |
| Button clicks | A short click when a button is pressed in the menu. Off by default. RP2350 boards only. |
| Menu Font Color / Menu Font Back Color | Menu colors (0-63). The color palette is shown while one of these two entries is selected. RP2040 boards only. |
| Overscan fix in menu | For TVs that cut off the edges of the picture. **Off** (default), **Rows** leaves the top and bottom text rows of the menus blank, **Rows & columns** also leaves the first and last columns blank. The effect is shown while the setting is changed. It applies to the menus only, not to the game picture. |
| Fruit Jam VU Meter | Fruit Jam only. |
| Volume | Volume of the speaker or audio jack (-63 to +23 dB); START + LEFT/RIGHT changes it during a game. A short tune plays while it is selected. Fruit Jam, Olimex RP2040-PICO-PC and PicoPocket. |
| Button Layout | The buttons a game uses as the Master System's button 1 and 2. **NES** (default): Button1 and Button2. **SNES**: on a controller with four face buttons, the left and the bottom button: Y and B on a SNES controller, X and A on XInput, Square and Cross on DualShock/DualSense, y and b on a Wii Classic controller. The menu and the button combinations are not affected. NES and Genesis controllers keep their buttons. A NES Classic controller on the Wii port cannot be told apart from a Wii Classic controller; use **NES** with it. |
| YM2413 FM | FM sound for the Japanese Master System games that use it. Off by default. HSTX boards only. Changing it reboots the board to switch the processor clock, also when changed in-game, so change it from the main menu. See [YM2413 FM sound](#ym2413-fm-sound). |
| System info | Show the version, the board the program was built for (its name and `HW_CONFIG` number), a QR code that links to this repository, and the available space and size of the SD card, the flash memory, the internal SRAM and, when it is fitted, PSRAM. The available flash memory is the room for a game, whether or not a game is stored there. RP2350 boards only. |
| Controller Test | Show a gamepad graphic that follows the controller you last pressed a button on, plus a list of connected input sources. Useful for checking wiring and button mappings. Hold SELECT + UP for 2 seconds to exit. |
| Enter BOOTSEL Mode | Reboot into BOOTSEL so you can flash new firmware. |
| USB drive mode | Show the SD card on a computer as a USB drive, so games can be added or removed without taking the card out. See [USB drive mode](#usb-drive-mode). Menu only, not available in-game. |
| Reboot | Restart the board. During a game the button must be pressed twice, because progress that has not been saved is lost. Not present when running under pico-bootLoader, where **Return to boot loader** does the same. |

> [!NOTE]
> In the graphical menu of RP2350 boards, changes are saved when the settings are closed, see [Graphical menu](#graphical-menu-rp2350). In the text menu of RP2040 boards, changes are only applied when you select **SAVE**. **CANCEL** or Button1 discards them, **DEFAULT** restores the default values. Press SELECT on any setting to jump straight to the SAVE/CANCEL/DEFAULT row.

## USB drive mode

USB drive mode presents the SD card to a computer as a USB mass storage device, so games can be added or removed without taking the card out of the console. Connect the console to the computer, open the [settings menu](#settings-menu) with SELECT from the menu and choose **USB drive mode**. The card appears on the computer as a removable drive.

The entry is only offered when the settings menu is opened from the menu. It is not available while a game is running: the running game holds its save files open and its rom is mapped out of flash, and letting the computer rewrite the card underneath that would corrupt both.

When you are finished, eject the drive on the computer. The console notices this and leaves USB drive mode by itself. Pressing Button1 on the console leaves as well, for when no computer is attached. If no computer connects within 20 seconds, the console leaves USB drive mode by itself. The rom list is re-read on the way out, so files added from the computer appear without having to restart.

> [!NOTE]
> Transfers are slow. The console is a USB full-speed device and reaches the card a sector at a time over SPI, so copying is far slower than reading the card in a card reader. USB drive mode is meant for adding or replacing a few games. For filling a card, or for copying a large amount of data, take the card out and use a card reader.

Behaviour depends on where controllers are connected on your board.

| Board | Behaviour |
| ----- | --------- |
| Controllers on a separate USB port (boards built with PIO USB, such as the Fruit Jam) | The console's own USB port is free, so controllers keep working and the screen stays on. The menu returns to the rom list when you are done. |
| Controllers on the console's own USB port | That port is the one connected to the computer, so a USB controller cannot be used while the card is mounted. Press Button1 on a controller in the NES controller port, or eject the drive on the computer. The console restarts afterwards. |
| RP2040 boards | As above, and the screen is switched off for as long as the card is mounted. These boards cannot drive the video output while the computer is reading the card. The menu explains this first and lets you go back without mounting anything. |

On the Fruit Jam with the [Touch Deck](#fruit-jam-touch-deck) (HW_CONFIG 19), the USB-C port is also the serial port for log messages. Entering and leaving USB drive mode disconnects and reconnects the port for about a second, as the drive is added to it and removed again.

> [!CAUTION]
> Eject the drive on the computer rather than pressing Button1. Ejecting makes the computer write out anything it still had cached, and the console leaves USB drive mode on its own once it has. Pressing Button1 while the computer still has the drive open can leave files on the card incomplete.

## Emulator (in game)
Gamepad buttons:
- SELECT + START, Xbox button: opens the [settings menu](#settings-menu). From there, you can:
  - Quit the game and return to the SD card menu
  - Reset the game
  - Manage save states.
  - Adjust settings and resume your game.
- SELECT + UP/SELECT + DOWN: switches screen modes. On the HSTX boards listed under [YM2413 FM sound](#ym2413-fm-sound) this toggles scanlines instead. Not on the [Fruit Jam Touch Deck](#fruit-jam-touch-deck), which has no scanlines.
- START + Button2 : Toggle framerate display
- START + DOWN : (quick) Save state. (slot 5)
- START + UP : (quick) Load state. (slot 5)
- **Boards with HSTX video, the Fruit Jam Touch Deck and the PicoPocket with a Pico 2 only**: SELECT + Button1/SELECT + Button2: Cycle the picture size of the running game. Game Gear: Normal, 3x and Fit (fills the height of the screen). At 3x and Fit a narrow bezel is shown beside the game: the artwork of the game's own bezel, or the front of a Game Gear. Master System and SG-1000: Normal and Fit (fills the whole screen; a game in the 224-line mode, such as Micro Machines, fills the height). The sizes can also be set under Game Gear size and Master System size in the settings menu. On the Touch Deck the sizes are scaled to its smaller display, see [Fruit Jam Touch Deck](#fruit-jam-touch-deck).
- **Pimoroni Pico DV Demo Base and Murmulator M1 only**: SELECT + LEFT: Switch audio output to the speakers connected to the line-out jack. The speaker setting will be remembered when the emulator is restarted.
- **Fruit Jam, Olimex RP2040-PICO-PC and PicoPocket**: START + LEFT/RIGHT: Adjust the volume of the speaker or audio jack.
- **Fruit Jam Only** 
  - Plugging in headphones mutes the built-in speaker; unplugging them turns it back on.
  - pushbutton 2 (on board) or SELECT + RIGHT: Toggles the VU meter on or off. (NeoPixel LEDs light up in sync with the music rhythm)
- **Genesis Mini Controller**: When using a Genesis Mini 3 button controller, press C for SELECT. On the 8-button Genesis controllers, MODE acts as SELECT.
- **USB-keyboard**: When using an USB-Keyboard
  - Cursor keys: up, down, left, right
  - A: Select
  - S: Start
  - Z: Button2
  - X: Button1
  - C: Button3. In the menu this opens the [recently played list](#recently-played-games).

# Music Playback in menu (RP2350 Only)

The menu allows you to play music files. Files must meet the following requirements:

- **Format:** WAV  
- **Bit depth:** 16-bit  
- **Sample rate:** 44.1 kHz  
- **Channels:** Stereo  
- **File extension:** `.wav`  

## How to Play
1. Select a music file from the menu.
2. Press **Button2** or **START** to start playback.
3. Press **Button2** or **START** again to stop playback.

## Converting MP3 to WAV
You can easily convert MP3 files to WAV using [Audacity](https://www.audacityteam.org/):

1. Open the MP3 file in Audacity.
2. Go to **File → Export → Export Audio**.
3. Choose the following settings:
   - **Format:** WAV (Microsoft)
   - **Channels:** Stereo
   - **Sample rate:** 44,100 Hz
   - **Encoding:** Signed 16-bit PCM
4. Copy the exported WAV file to the SD card.

## Using metadata.

| RP2040 | RP2350 |
|:--:|:--:|
| <img src="assets/screenshots/info_rp2040.png" width="400" alt="RP2040: box art, details and the start of the description of Alex Kidd in Miracle World"> | <img src="assets/screenshots/info_rp2350.png" width="400" alt="RP2350: box art, details and the description of Alex Kidd in Miracle World"> |
| Information screen | Information screen with a description that scrolls |

Download the metadata pack from the [releases page](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest/download/SMSPlusMetadata.zip) It contains box art, game info and themed borders/bezels for many Master System, Game Gear and SG-1000 games. The metadata is used in the menu to show box art and game info when a rom is selected.  When the screensaver is started, random box art is shown. Extra on RP2350 boards: When in-game, themed borders/bezels are shown around the game screen.

- Download pack [here](https://github.com/PicoPlus-devel/pico-smsplus/releases/latest/download/SMSPlusMetadata.zip).  
  - Extract the zip contents to the **root of the SD card**. Use a card reader for this: the pack consists of thousands of small files, and copying them in [USB drive mode](#usb-drive-mode) takes a very long time.  
  - In the menu:  
    - Highlight a game and press **START** → show cover art and metadata.  
    - The full description: on RP2350 boards UP/DOWN scrolls it by a line and LEFT/RIGHT by a page, on RP2040 boards **SELECT** shows it.
    - Press **Button1** → return to menu.  
    - Press **START** or **Button2** → start the game.
  - On RP2350 boards the menu keeps the checksums of the games it has read in `/Metadata/SMS/romcrc.dat` (64.5 KB), so a game is read only once. The file can be deleted at any time; it is then created again.
  - **RP2350-only**: In-game: A themed bezel is shown. **Border** in the settings menu selects the bezel of the game (*Game-Specific*), for Game Gear games a drawing of the Game Gear (*Game Gear Console*), or no bezel (*Off*). With *Game-Specific*, a Game Gear game without its own bezel shows the console.

| Master System | SG-1000 |
| ------------- | ------- |
| <img src="assets/screenshots/bezel_sms.png" width="320" alt="Sonic The Hedgehog 2 for the Master System with its bezel"> | <img src="assets/screenshots/bezel_sg.png" width="320" alt="Bomb Jack for the SG-1000 with its bezel"> |

| Game Gear, Themed | Game Gear, Console |
| ----------------- | ------------------ |
| <img src="assets/screenshots/bezel_gg.png" width="320" alt="Aladdin for the Game Gear with its bezel"> | <img src="assets/screenshots/bezel_console.png" width="320" alt="Aladdin in a drawing of the Game Gear"> |

The bezels of the pack are made by `tools/mkbezels.py`, from the sources listed under [Credits](#credits). A description is at the top of that file.


***

## Building from source

Use the bld.sh script to build the project. Build using Ubuntu Linux or WSL on Windows. See the Pico SDK installation instructions on how to set up the build environment.

Use ./bld.sh -h for options.

The resulting .uf2 file will be in the releases/ folder. Copy it to the Pico when in bootloader mode.

The emulator core can also be run on Linux without a board, for testing and debugging. See [hosttest/README.md](hosttest/README.md).

***

## Credits

This emulator is other people's work brought together on a Pico.

**Emulation**

- [SMS Plus](https://segaretro.org/SMS_Plus) by **Charles MacDonald** — the Sega Master System and Game Gear emulator core this project is built on.
- The SG-1000 (TMS9918A) video modes are ported from **SMS Plus GX** by **Charles MacDonald** and **Eke-Eke**, as included in [retro-go](https://github.com/ducalex/retro-go).
- Detection of the Taiwanese SG-1000 RAM expansion is based on [PicoDrive](https://github.com/notaz/picodrive).
- The Z80 CPU core is **Juergen Buchmueller**'s portable Z80 emulator. It has its own terms, which do not allow commercial use without the permission of its author. They are stated in [smsplus/z80.c](smsplus/z80.c).
- [emu2413](https://github.com/digital-sound-antiques/emu2413) by **Mitsutaka Okazaki** — YM2413 (OPLL) FM sound for the Japanese Master System games that use it.

**Video and sound output**

- [pico_hdmi](https://github.com/fliperama86/pico_hdmi) by [@fliperama86](https://github.com/fliperama86) — the HSTX driver that carries picture and sound over HDMI on the RP2350 boards, and a great deal of help along the way.
- [pico-infones](https://github.com/shuichitakano/pico-infones) by **Shuichi Takano** — the PicoDVI video path and the USB HID gamepad handling this project inherited.
- [PicoDVI](https://github.com/Wren6991/PicoDVI) by **Luke Wren** ([@Wren6991](https://github.com/Wren6991)) — the DVI-over-HDMI implementation underneath it.

**Libraries and drivers**

- [pico_fatfs](https://github.com/elehobica/pico_fatfs) by [@elehobica](https://github.com/elehobica), wrapping [FatFs](http://elm-chan.org/fsw/ff/00index_e.html) by **ChaN** — SD card access.
- [tusb_xinput](https://github.com/Ryzee119/tusb_xinput) by **Ryan Wendland** ([@Ryzee119](https://github.com/Ryzee119)) — Xbox controller support.
- [Pico-PIO-USB](https://github.com/sekigon-gonnoc/Pico-PIO-USB) by [@sekigon-gonnoc](https://github.com/sekigon-gonnoc) — the second USB port on the boards that have one.
- [lwmem](https://github.com/MaJerle/lwmem) by **Tilen Majerle** ([@MaJerle](https://github.com/MaJerle)) — allocator used for the PSRAM heap.
- [Adafruit_ColecoJam](https://github.com/cogliano/Adafruit_ColecoJam) by **Dan Cogliano** ([@cogliano](https://github.com/cogliano)) — USB drive mode is derived from it.
- [PicoPlusPsram](https://github.com/AndrewCapon/PicoPlusPsram) by **Andrew Capon** ([@AndrewCapon](https://github.com/AndrewCapon)) — PSRAM detection and setup.
- The (S)NES and Wii Classic controller support goes back to work by **Phil Burgess** ([@PaintYourDragon](https://github.com/PaintYourDragon)) and **Adafruit**.

**Hardware**

- The **PicoNES PCB** was designed by **John Edgar Park** ([@johnedgarpark](https://twitter.com/johnedgarpark)).
- The **PicoNES Mini** and **PicoNES Micro** PCBs, and the 3D-printed cases for all of them, were designed by **Gavin Knight** ([DynaMight1124](https://github.com/DynaMight1124)).
- The [metadata pack](#using-metadata) — the box art, game info and themed borders/bezels on the SD card — was put together by **Gavin Knight** ([DynaMight1124](https://github.com/DynaMight1124)). The bezels were renewed for v0.37. Those for the Master System and Game Gear still use the artwork of Gavin's bezels where a game had one.
- The bezel beside an enlarged Game Gear picture (`assets/SideBezelGG.png`) comes from the [borders for Retro-Go](https://github.com/DynaMight1124/retro-go-covers/releases/tag/borders), put together by **Gavin Knight** from the bezels of [drkhrse](https://github.com/drkhrse/drkhrse_miyoo_bezels) and [mugwomp93](https://github.com/mugwomp93/muOS_Customization).
- The logos on the bezels, and the box art used for the other bezels, come from [libretro-thumbnails](https://github.com/libretro-thumbnails). The names and checksums of the games come from [No-Intro](https://no-intro.org/) by way of [libretro-database](https://github.com/libretro/libretro-database), and [IGDB](https://www.igdb.com/) was used to find the different versions of a game.
- **Murmulator M1 and M2** support was contributed by [@javavi](https://github.com/javavi).
- **Olimex RP2040-PICO-PC** support, including sound through its audio jack, was contributed by [DnCraptor](https://github.com/DnCraptor).
- **Pico Computer 3** support was contributed by [@javavi](https://github.com/javavi).
- The **PCB for the Waveshare RP2350-PiZero** was designed by Liu Szuping ([szuping](https://github.com/szuping)).
- Thanks to [@Layer812](https://github.com/Layer812) for testing the I2S audio output and providing feedback.

**This project**

- **pico-smsplus** — the port to the Pico, the menu, the settings screen and the board support — is by **Frank Hoedemakers** ([@fhoedemakers](https://github.com/fhoedemakers)).
- The menu, settings, controller handling and board configurations are shared with [pico-infonesPlus](https://github.com/PicoPlus-devel/pico-infonesPlus) and the other emulators in the family through [pico_shared](https://github.com/PicoPlus-devel/pico_shared).
- Part of the code and documentation, including the graphical menu with the picture and the tune of its splash screen, the drawing of the Game Gear around the picture, and the tool that makes the bezels of the metadata pack, was written with the assistance of **[Claude Code](https://claude.com/claude-code)**, Anthropic's agentic coding tool.

***


