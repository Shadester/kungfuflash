# Kung Fu Flash v1.55L

Fork of [Kung Fu Flash](https://codeberg.org/KimJorgensen/KungFuFlash) v1.55, a Commodore 64 cartridge based on an STM32F405.
The L version also starts without an SD card. See "Version 1.55L" in `README.md`.

## Tools

| Tool | Version | Used for |
|---|---|---|
| xPack `arm-none-eabi-gcc` | **10.3.1-2.3** | `firmware/` |
| `cc65` | 2.19 | `launcher/` and `3rd_party/libef3usb` |
| `make` | macOS version works | Build |
| `dfu-util` | Any | Optional: recovery via USB |

Use exactly this GCC version. It builds the v1.55 source to a file that is identical to the official release.
Newer versions make larger code: 13.3, 14.2, 14.3 and 15.2 all did, and v1.55L has only 8 bytes free.

Install on macOS (Apple silicon):

```sh
brew install cc65 dfu-util

V=10.3.1-2.3
F=xpack-arm-none-eabi-gcc-$V-darwin-arm64.tar.gz
mkdir -p ~/.local/xpack-arm-gcc-$V
curl -LO https://github.com/xpack-dev-tools/arm-none-eabi-gcc-xpack/releases/download/v$V/$F
echo "a207301fb6c136f661a09024eb49424adf74cbc952a4cff150dfc7927206ab1a  $F" | shasum -a 256 -c
tar xf $F -C ~/.local/xpack-arm-gcc-$V --strip-components=1
```

## Build

```sh
cd firmware
make clean
make version=1.55L GCC_PATH=$HOME/.local/xpack-arm-gcc-10.3.1-2.3/bin
```

- Output: `firmware/build/KungFuFlash_v1.55L.upd`, always 65536 bytes (48 KB firmware + 16 KB launcher).
- The version comes only from `version=`. Without it, the version is `1.XX`.
- Run `make clean` before you change the version, because old object files keep the old version text.
- `make clean` deletes `firmware/build/`. Copy files that you want to keep to `release/`.
- `release/KungFuFlash_v1.55L.upd` is the older build, without CRT via USB. Commit `6df173a` gives a file identical to it.

## Constraints

- The firmware must fit in 48 KB. If it does not, the linker reports ``region `FLASH' overflowed``.
- C64 bus timing is critical. After a change, compare the disassembly of the `*_handler` functions with a v1.55 build. The instructions must not change.
- `main.c` includes all other `.c` files, so the include order matters.
- Some files use CRLF and some use LF. Keep the line endings of each file.
- There are no automated tests. Test on a real C64, with and without an SD card.
- Keep the firmware update from the SD card working. It is the normal way back to v1.55.

## Code for the L version

- `firmware/main.c`: boot flow with and without a card
- `firmware/menu_no_sd.c`: "No SD card" page and the search for a card
- `firmware/menu.c`: `menu_loop()` leaves the page when a card is found
- `firmware/loader.c`: `usb_load_crt()` receives a CRT file via USB. The PC side is `send_crt()` in kff-rs (`crates/kff-core/src/launcher.rs`), so change both together
- `firmware/stm32f4xx/usb.c`: `usb_poll_reset()` polls USB without its interrupt while a CRT or disk image runs, only for the reset request
- `firmware/eapi.c`: without a card, EasyFlash writes are not saved and erase fails
