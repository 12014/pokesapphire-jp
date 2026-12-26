graphics/fonts/font0.1bpp: graphics/fonts/font0.png
	$(RSFONT) $< $@ 240 1

graphics/fonts/font1.1bpp: graphics/fonts/font1.png
	$(RSFONT) $< $@ 256 0

graphics/fonts/font3.4bpp: graphics/fonts/font3.png
	$(RSFONT) $< $@ 508 0

graphics/fonts/font4.4bpp: graphics/fonts/font4.png
	$(RSFONT) $< $@ 220 0

graphics/fonts/font6_braille.1bpp: graphics/fonts/font6_braille.png
	$(RSFONT) $< $@ 192 0

