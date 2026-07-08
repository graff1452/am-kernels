# am-kernels

Personal fork of [NJU-ProjectN/am-kernels](https://github.com/NJU-ProjectN/am-kernels)
(branch `ics2021`), extended with two programs of my own under `tests/`.

This repo is meant to be cloned **inside** an `ysyx-workbench/` checkout (see
[OSOC](https://github.com/graff1452/OSOC)), since programs here build against AM
(the Abstract Machine library) via `$AM_HOME`.

## Setup

```bash
# from inside ysyx-workbench/, with AM_HOME already set (see OSOC's README)
git clone git@github.com:graff1452/am-kernels.git
```

## My additions

### `tests/my-screensaver/`

A GUI screensaver built on AM's display/timer/keyboard APIs.

- Fills a 400×300 window with a smooth linear-interpolated color gradient, cycling
  between random target colors from a fixed palette
- Holding any key speeds up the gradient; releasing returns it to normal speed
- `ESC` calls `halt(0)` to exit cleanly

```bash
cd tests/my-screensaver
make ARCH=native run
```

### `tests/minirvemu-gui/`

A from-scratch RISC-V (`minirv`, 8-instruction subset) instruction set simulator with
full memory-mapped video output, built on top of AM's `AM_GPU_FBDRAW`.

- All 8 `minirv` instructions (`add`, `addi`, `lui`, `lw`, `sw`, `lbu`, `sb`, `jalr`)
- `ebreak`-based automatic pass/fail detection (`HIT GOOD TRAP` / `HIT BAD TRAP`)
- Video memory decode over `[0x20000000, 0x20040000)`, matching the F6 Logisim
  hardware's address scheme exactly (X = bits `[9:2]`, Y = bits `[17:10]`, 24-bit RGB)
- Program (`vga.hex` → `vga.bin`) is embedded as a C byte array (`vga_data.h`) rather
  than loaded from a file, since AM's `klib` has no filesystem support — this also
  means the same code should run unmodified on bare-metal AM targets later

```bash
cd tests/minirvemu-gui
make ARCH=native run
```

To regenerate `vga_data.h` from a different `.hex` file:
```bash
tail -n +2 program.hex | sed -e 's/.*: //' -e 's/ /\n/g' \
  | sed -e 's/\(..\)\(..\)\(..\)\(..\)/\4 \3 \2 \1/' \
  | xxd -r -p > program.bin
xxd -i program.bin > vga_data.h
```
(Then update the array/length names referenced in `minirvemu.c` to match.)

## Everything else

Unmodified upstream AM test kernels — clock, keyboard, and display API examples used as
references while building the two programs above. See the original project for details.
