# TypeAhead

Type the first few letters of a file or drawer name to jump straight to it, in
AmigaOS Workbench windows and in the ASL file requester.

TypeAhead by TjLaZer 2026 - version 1.4

## Download

Ready-to-use packages are in [`release/`](release/):

| File | Contents |
|------|----------|
| `TypeAhead_v1.4_TjLaZer_2026.lha` | Program, icon, ReadMe and source (Amiga LHA archive) |
| `TypeAhead_v1.4_TjLaZer_2026.adf` | The same on an Amiga floppy disk image |
| `TypeAhead_v1.4_TjLaZer_2026.zip` | The same as a zip |

Install by copying `TypeAhead` and `TypeAhead.info` to `SYS:WBStartup`.

## What it supports

- **Workbench 3.1** (`workbench.library` 40.5 in ROM): its own type-ahead search
  in drawer windows and the main Workbench window, in icon and text views.
- **Workbench 3.5/3.9** (`workbench.library` 44+): sets Workbench's built-in
  "type restart time" from the `TIMEOUT` Tool Type (default 3 s, changed to 1 s).
- **ASL file requester** (`asl.library` 40.x and 45.x): autocomplete in the File field.
- Runs on 68000 and up. Nothing is changed on disk; all patches are made in memory
  and removed when TypeAhead quits.

Full details are in [`TypeAhead.readme`](TypeAhead.readme).

## Building

The source is in [`src/`](src/). It is built with the GNU m68k cross compiler and
converted to an Amiga hunk executable with `elf2hunk.py` (needs Python and pyelftools):

```
cd src
sh build.sh TypeAhead TypeAhead.c
```

`genlvo.py` regenerates `lvo.h` (inline library call stubs) if more calls are added.
