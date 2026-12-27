#!/bin/sh
# Compares "Pocket Monsters - Ruby (Japan).gba" and pokeruby_jp.gba

mkdir -p build
# create baserom.txt if necessary
if [ "Pocket Monsters - Ruby (Japan).gba" -nt build/baserom-ruby.txt ]; then
	hexdump -C "Pocket Monsters - Ruby (Japan).gba" > build/baserom-ruby.txt
fi

hexdump -C pokeruby_jp.gba > build/pokeruby_jp.txt

diff -u build/baserom-ruby.txt build/pokeruby_jp.txt | less
