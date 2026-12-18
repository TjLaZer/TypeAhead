#!/bin/sh
# build.sh out.exe file.c [more.c ...]
set -e
out=$1; shift
CF="-m68000 -Os -fomit-frame-pointer -ffreestanding -fno-builtin -nostdlib -fno-pic -fno-pie -fno-asynchronous-unwind-tables -fno-stack-protector -Wall -Wno-unused-function"
objs=""
m68k-linux-gnu-gcc -c start.S -o /tmp/start.o
for f in "$@"; do o=/tmp/$(basename $f).o; m68k-linux-gnu-gcc $CF -c $f -o $o; objs="$objs $o"; done
m68k-linux-gnu-ld -q -T link.ld -o /tmp/$(basename $out).elf /tmp/start.o $objs $(m68k-linux-gnu-gcc -m68000 -print-libgcc-file-name)
python3 elf2hunk.py /tmp/$(basename $out).elf $out
