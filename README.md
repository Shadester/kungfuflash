# Kung Fu Flash

Cartridge for the Commodore 64 that packs a punch.

![Kung Fu Flash Launcher](pics/launcher.jpg)

Kung Fu Flash can emulate different cartridge types, load PRG files and use D64 disk images.
Just place your desired CRT, PRG or D64 files on a FAT formatted microSD card and use the built-in launcher to execute them.

## Version 1.55L

This is a modified version of Kung Fu Flash v1.55. The official v1.55 waits at start until an SD card is inserted. The L version also starts without one.

Without an SD card:

* The launcher shows a "No SD card" page
* PRG and P00 files can be sent from a PC via [USB](#usb-port)
* BASIC, the kill options and the diagnostic tool are available
* Settings and the phi2 offset can't be saved, as they are stored on the SD card
* Disk images can't be started
* CRT files can only be started via USB, and what an EasyFlash program saves is lost at reset

With an SD card, it is intended to work as v1.55. If the card is inserted or found later, the C64 is reset and the normal start continues.

The L version has not yet been tested on a real C64.

Firmware files for v1.55L and the official v1.55 are in the [release](release) folder. To go back, select the v1.55 file in the launcher, or [install it via USB or SWD](firmware/README.md).
See [CLAUDE.md](CLAUDE.md) for how to build the firmware.

### CRT files via USB

The current build of v1.55L also has:

* CRT files can be sent via USB with `kff run game.crt` from [kff-rs](https://github.com/Shadester/kff-rs). As with a CRT from the SD card, the first 64 KB stay in RAM and only the rest is written to flash memory. If flash memory already has the same data, it is not written again (needs a `kff` version that supports this)
* `kff reset` also works while a CRT or a disk image runs. USB does nothing else then
* Data from USB is received faster

The first build of v1.55L did not have this, but shows the same version. If `kff run game.crt` asks for a newer build, install the file from the release folder again.

## Hardware

There are three buttons on the cartridge; a reset button, a menu button for starting the launcher, and a special button that is used by the freezer cartridges.

![Cartridge Case](pics/cartridge_case2.jpg)

The PCB will fit the Stumpy Cartridge Case from TFW8b, you just need to drill some holes for the buttons and make a cut for the microSD card.
If you have mounted the USB connector you will need to cut a hole for that as well.

You can also 3D print a cartridge case as the one designed by bigby, [see here](https://www.thingiverse.com/thing:4153414).

![Kung Fu Flash PCB](pics/pcb_rev2.jpg)

The gerber files and BOM can be found [here](https://codeberg.org/KimJorgensen/KungFuFlash/releases/tag/rev.2).

## Supported Cartridges

The following cartridge types are currently supported:

* Generic cartridge (8k, 16k, Ultimax)
* Action Replay v4.x/v5/v6
* KCS Power Cartridge
* Final Cartridge III(+)
* Simons' BASIC
* Fun Play, Power Play
* Super Games
* Ocean type 1
* Epyx Fastload
* C64 Game System, System 3
* WarpSpeed
* Dinamic
* Zaxxon, Super Zaxxon
* Magic Desk, Domark, HES Australia
* Super Snapshot v5
* Comal-80
* Ross
* EasyFlash
* Prophet64
* Freeze Frame
* Freeze Machine
* MACH 5
* Pagefox
* RGCD, Hucky
* Drean
* C128 Generic cartridge (external function ROM)
* WarpSpeed 128

## Supported File Types

The following file types are currently supported:

* Cartridge (CRT)
* C64/C128 generic cartridge (ROM, BIN)
* Disk image (D64, D71, D81)
* Tape image (T64)
* Program (PRG, P00)
* Firmware update (UPD)
* Text document (TXT, NFO, 1ST)

## USB Port

The USB port allows programs or disk images to be transferred from/to a PC using the EasyFlash 3 USB protocol.
The USB port is active when:

* The Kung Fu Flash launcher is running
* A program is started using "Load" in the file options menu (SHIFT+RETURN)
* BASIC is started via F7 in the launcher

Kung Fu Flash shows up as a standard serial port when connected to a PC not requiring any custom drivers to be installed.
This means, however, that the EasyFlash 3 program on the PC side must be modified to support Kung Fu Flash.
For that reason a modified version of [EasyFlash 3 USB Utilities](3rd_party/ef3utils) and [EasyFlash 3 BBS](3rd_party/ef3bbs) has been included in this repository.

## Firmware Update

Just place the KungFuFlash_v1.xx.upd file on the SD card and select the file in the launcher to initiate the firmware update.
The newest firmware can be found [here](https://codeberg.org/KimJorgensen/KungFuFlash/releases/).

For initial firmware installation, [see here](firmware/README.md).

## Limitations

Kung Fu Flash is a so called Software Defined Cartridge where a fast microcontroller emulates cartridge hardware in software.
This makes it extremely flexible, allowing different cartridge types to be supported at a relative low cost.

However, it can be challenging to get the C64 bus timing correct in software and in some places the timing is very close to the limit.
Even though Kung Fu Flash has been tested on different models of the Commodore 64, there is a chance that it doesn't work correctly on your specific model, or requires [phi2 offset adjustment](firmware/README.md#diagnostic).
Use it at your own risk!

Kung Fu Flash will work with the PAL and NTSC version of the Commodore 64 or Commodore 128.

Disk drive emulation is using kernal vectors and will not work with fast loaders or software that uses direct hardware access which a lot of games does.
Currently REL files are not supported and only a subset of the Commodore DOS commands are supported.

## Thanks

Kung Fu Flash was based on or uses other open source projects:

* [EasyFlash 3](https://bitbucket.org/skoe/easyflash) by Thomas Giesel
* [Draco Browser](https://csdb.dk/release/?id=89910) by Sascha Bader
* [fatfs-stm32](https://github.com/colosimo/fatfs-stm32) by Aurelio Colosimo
* [FatFs](http://elm-chan.org/fsw/ff/00index_e.html) by ChaN
* [libusb_stm32](https://github.com/dmitrystu/libusb_stm32) by Dmitry Filimonchuk
* [stm32f4-bare-metal](https://github.com/fcayci/stm32f4-bare-metal) by Furkan Cayci
* [OpenC64Cart](https://github.com/SukkoPera/OpenC64Cart) by Giorgioggì
* [EasyFlash 3 USB Utilities](https://csdb.dk/release/?id=150097) by Tomaz Kac
* [Disk2easyflash](https://csdb.dk/release/?id=150323) by ALeX Kazik

and a few others. Please check the individual files for their license.

Thanks to Bjørn N. Jørgensen for giving this project its name.

Special thanks to the author of [Sidekick64](https://github.com/frntc/Sidekick64) Carsten Dachsbacher for his support and inspiration.
