# N642CTR Beta 0.1

An experimental **static-recompilation prototype** for Nintendo 64 MIPS code,
targeting the Old 3DS first.

## What this build actually does

- Runs as a 3DS homebrew `.3dsx` application.
- Decodes a small, documented subset of MIPS III-style instructions.
- Emits corresponding **ARM-state instruction words** for a small subset.
- Opens `sdmc:/3d64/myrom.z64` and checks its N64 ROM header and byte order.
- Reads only the 64-byte header (does not load the entire ROM into Old 3DS RAM).
- Prints the input MIPS words and generated ARM words for inspection.
- Includes a host-buildable test mode for checking the translator.

## What it does NOT do yet

This is not an N64 emulator and it does not boot ROMs or games. The SD loader
only opens the specified file and validates its header. Beta 0.1 does not
implement the N64 memory map, RSP, RDP, audio, controller hardware,
complete MIPS III semantics, executable-code linking, or execution of generated
ARM code. Those are later milestones.

The ARM output is a prototype translation stream, not a complete runnable
game executable. Unsupported instructions are reported rather than silently
miscompiled.

## Supported instruction subset

- `ADDU rd, rs, rt`
- `SUBU rd, rs, rt`
- `AND rd, rs, rt`
- `OR rd, rs, rt`
- `XOR rd, rs, rt`
- `ADDIU rt, rs, immediate`
- `ORI rt, rs, immediate`
- `LUI rt, immediate`
- `SLL rd, rt, shift`
- `SRL rd, rt, shift`
- `JR rs` (recognized, but emitted as an unsupported control-flow marker)

Register zero is treated as constant zero. MIPS registers 1–14 are mapped
to ARM registers r1–r14 for this prototype. Register mapping is intentionally
simple and is not yet a complete ABI/calling-convention solution.

## Build on a devkitARM/devkitPro environment

Install devkitPro with the 3DS development tools, then run:

```sh
make
```

Output: `N642CTR.3dsx`

Copy the `.3dsx` to your SD card, for example:

`/3ds/N642CTR/N642CTR.3dsx`

Create `/3d64/` on the SD card and put your legally obtained ROM there as
`/3d64/myrom.z64`. The application opens it as `sdmc:/3d64/myrom.z64`.

Launch it from Homebrew Launcher.

## Host-side test

With a C++17 compiler:

```sh
g++ -std=c++17 -Wall -Wextra -O2 source/translator.cpp source/main.cpp -o n642ctr-test
./n642ctr-test
```

The 3DS build uses `source/3ds_main.cpp` and `source/rom_loader.cpp`; the host test uses `source/main.cpp`.

## Beta 0.1 success criteria

A successful test displays each sample MIPS instruction, its decode result,
and the ARM instruction word emitted by the prototype translator.
