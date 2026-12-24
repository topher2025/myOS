# <>OS

## Operational stage

- **2026-12-23** — Bootable kernel.

## Features

- **2026-12-23** — Limine boot support.
- **2026-12-23** — 32-bit RGB framebuffer gradient.
- **2026-12-23** — Freestanding memory routines.
- **2026-12-24** — 5×7 bitmap font and framebuffer text rendering.

## Repository layout

- `src/` — kernel source code.
- `third_party/` — external headers and code.
- `scripts/` — build and image creation scripts.
- `build/` — generated build dependencies and ISO staging files.
- `iso/` — generated bootable ISO images.
- `bin/` and `obj/` — compiled kernel and object files.

## Running it

Build the kernel and create a bootable ISO:

```sh
make
sh scripts/iso.sh 0.1.0
```

The script downloads and builds the Limine binaries, stores temporary files
under `build/`, and creates `iso/myos-0.1.0.iso`. Pass a different version
for each build you want to keep; rebuilding with the same version overwrites
that ISO. If omitted, the version defaults to `dev`. The script requires
`curl`, `make`, `gzip`, `tar`, and `xorriso`; the kernel build also requires a
C compiler and linker. Then boot the ISO in QEMU:

```sh
qemu-system-x86_64 -m 256M -cdrom iso/image-0.1.0.iso
```
