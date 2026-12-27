#!/bin/sh
# Compares "Pocket Monsters - Sapphire (Japan).gba" and pokesapphire_jp.gba

mkdir -p build
# create baserom.txt if necessary
if [ "Pocket Monsters - Sapphire (Japan).gba" -nt build/baserom-sapphire.txt ]; then
	hexdump -C "Pocket Monsters - Sapphire (Japan).gba" > build/baserom-sapphire.txt
fi

hexdump -C pokesapphire_jp.gba > build/pokesapphire_jp.txt

diff -u build/baserom-sapphire.txt build/pokesapphire_jp.txt | less
