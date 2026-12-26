TOOLCHAIN := $(DEVKITARM)
COMPARE ?= 0

ifeq (compare,$(MAKECMDGOALS))
  COMPARE := 1
endif

# Default make rule
all: rom

# don't use dkP's base_tools anymore
# because the redefinition of $(CC) conflicts
# with when we want to use $(CC) to preprocess files
# thus, manually create the variables for the bin
# files, or use arm-none-eabi binaries on the system
# if dkP is not installed on this system

ifneq (,$(TOOLCHAIN))
ifneq ($(wildcard $(TOOLCHAIN)/bin),)
export PATH := $(TOOLCHAIN)/bin:$(PATH)
endif
endif

PREFIX := arm-none-eabi-
OBJCOPY := $(PREFIX)objcopy
AS := $(PREFIX)as

LD := $(PREFIX)ld
NM := $(PREFIX)nm
OBJDUMP := $(PREFIX)objdump

# note: the makefile must be set up so MODERNCC is never called
# if MODERN=0
MODERNCC := $(PREFIX)gcc

include config.mk

ifeq ($(OS),Windows_NT)
EXE := .exe
else
EXE :=
endif

ifeq (modern,$(MAKECMDGOALS))
  MODERN := 1
endif

# use arm-none-eabi-cpp for macOS
# as macOS's default compiler is clang
# and clang's preprocessor will warn on \u
# when preprocessing asm files, expecting a unicode literal
# we can't unconditionally use arm-none-eabi-cpp
# as installations which install binutils-arm-none-eabi
# don't come with it
ifneq ($(MODERN),1)
  ifeq ($(shell uname -s),Darwin)
    CPP := $(PREFIX)cpp
  else
    CPP := $(CC) -E
  endif
else
  CPP := $(PREFIX)cpp
endif
#### Tools ####

SHELL     := /bin/bash -o pipefail
ifeq ($(MODERN),0)
CC1       := tools/agbcc/bin/agbcc$(EXE)
else
CC1        = $(shell $(MODERNCC) --print-prog-name=cc1) -quiet
endif
CPP       := $(PREFIX)cpp
LD        := $(PREFIX)ld
OBJCOPY   := $(PREFIX)objcopy

# Variable filled out in other make files
AUTO_GEN_TARGETS :=
include make_tools.mk

SHA1SUM   := $(shell { command -v sha1sum || command -v shasum; } 2>/dev/null) -c
GBAGFX    := tools/gbagfx/gbagfx$(EXE)
RSFONT    := tools/rsfont/rsfont$(EXE)
WAV2AGB   := tools/wav2agb/wav2agb$(EXE)
MID2AGB   := tools/mid2agb/mid2agb$(EXE)
PREPROC   := tools/preproc/preproc$(EXE)
SCANINC   := tools/scaninc/scaninc$(EXE)
RAMSCRGEN := tools/ramscrgen/ramscrgen$(EXE)
GBAFIX    := tools/gbafix/gbafix$(EXE)
MAPJSON   := tools/mapjson/mapjson$(EXE)
JSONPROC  := tools/jsonproc/jsonproc$(EXE)

PERL := perl

ASFLAGS  := -mcpu=arm7tdmi -I include -I asm --defsym $(GAME_VERSION)=1 --defsym REVISION=$(GAME_REVISION) --defsym POKEMON_BOX=$(POKEMON_BOX) --defsym $(GAME_LANGUAGE)=1 --defsym DEBUG=$(DEBUG) --defsym MODERN=$(MODERN)
CPPFLAGS := -iquote include -Werror -Wno-trigraphs -D $(GAME_VERSION) -D REVISION=$(GAME_REVISION) -D POKEMON_BOX=$(POKEMON_BOX) -D $(GAME_LANGUAGE) -D DEBUG=$(DEBUG) -D MODERN=$(MODERN)
ifeq ($(MODERN),0)
CPPFLAGS += -I tools/agbcc/include -nostdinc -undef
CC1FLAGS := -g -mthumb-interwork -Wimplicit -Wparentheses -Wunused -Werror -O2 -fhex-asm
else
CC1FLAGS := -g -mthumb -mthumb-interwork -mabi=apcs-gnu -mcpu=arm7tdmi -O2 -fno-toplevel-reorder -fno-aggressive-loop-optimizations -Wno-pointer-to-int-cast -Wno-stringop-overflow
endif

ifneq (,$(NONMATCHING))
CPPFLAGS += -DNONMATCHING
ASFLAGS  += --defsym NONMATCHING=1
endif

#### Files ####

ROM := poke$(BUILD_NAME).gba
MAP := $(ROM:%.gba=%.map)
ELF := $(ROM:%.gba=%.elf)
SYM := $(ROM:%.gba=%.sym)
ROM_SIZE := 0x800000
ROM_SIZE_BYTES := 8388608
ROM_END := 0x8800000

BUILD_DIR := build/$(BUILD_NAME)
DATA_ASM_SUBDIR = data
DATA_SRC_SUBDIR = src/data
MID_SUBDIR := sound/songs/midi
MID_BUILDDIR := $(BUILD_DIR)/$(MID_SUBDIR)

# Reference ROMs must never participate in source builds.
REFERENCE_ROMS := $(wildcard baserom*.gba)
ifneq ($(REFERENCE_ROMS),)
$(error reference GBA files are forbidden: $(REFERENCE_ROMS))
endif

MID_SRCS := $(wildcard $(MID_SUBDIR)/*.mid)
ifeq ($(GAME_LANGUAGE),JAPANESE)
MID_SRCS := $(filter-out $(MID_SUBDIR)/mus_radio_tower_takeover.mid,$(MID_SRCS))
endif
MID_OBJS := $(patsubst $(MID_SUBDIR)/%.mid,$(MID_BUILDDIR)/%.o,$(MID_SRCS))

C_SOURCES    := $(wildcard src/*.c src/*/*.c src/*/*/*.c)
ASM_SOURCES  := $(wildcard src/*.s src/*/*.s asm/*.s data/*.s sound/*.s sound/*/*.s)
ASM_SOURCES  := $(filter-out data/gray_sun.s data/sparkle.s,$(ASM_SOURCES))

C_OBJECTS    := $(patsubst %.c,$(BUILD_DIR)/%.o,$(C_SOURCES))
ASM_OBJECTS  := $(patsubst %.s,$(BUILD_DIR)/%.o,$(ASM_SOURCES))
ALL_OBJECTS  := $(C_OBJECTS) $(ASM_OBJECTS) $(MID_OBJS)

OBJS_REL     := $(ALL_OBJECTS:$(BUILD_DIR)/%=%)

SUBDIRS        := $(sort $(dir $(ALL_OBJECTS)))
DATA_SRC_SUBDIR = src/data

GCC_VER = $(shell $(MODERNCC) -dumpversion)

ifeq ($(MODERN),0)
LIBDIRS := ../../tools/agbcc/lib
else
LIBDIRS := -L $(shell dirname $(shell $(MODERNCC) --print-file-name=libgcc.a)) -L $(shell dirname $(shell $(MODERNCC) --print-file-name=libc.a))
endif
LDFLAGS := $(LIBDIRS:%=-L %) -lgcc -lc -L../../libagbsyscall -lagbsyscall

ifeq ($(MODERN),0)
LD_SCRIPT := $(BUILD_DIR)/ld_script.ld
LD_SCRIPT_SRC := ld_script.ld
else
LD_SCRIPT := $(BUILD_DIR)/ld_script_modern.ld
LD_SCRIPT_SRC := ld_script_modern.ld
endif

# Special configurations required for lib files
ifeq ($(MODERN),0)
%src/siirtc.o:       CC1FLAGS := -mthumb-interwork
%src/agb_flash.o:    CC1FLAGS := -O1 -mthumb-interwork
%src/agb_flash_1m.o: CC1FLAGS := -O1 -mthumb-interwork
%src/agb_flash_mx.o: CC1FLAGS := -O1 -mthumb-interwork
%src/m4a.o:          CC1 := tools/agbcc/bin/old_agbcc$(EXE)
%src/libisagbprn.o:  CC1 := tools/agbcc/bin/old_agbcc$(EXE)
%src/libisagbprn.o:  CC1FLAGS := -mthumb-interwork
%src/text.o:             CC1FLAGS += -fdata-sections
%src/battle_message.o:        CC1FLAGS += -fdata-sections
%src/save.o:                  CC1FLAGS += -fdata-sections
endif


#### Main Rules ####

GAME_TARGETS := ruby ruby_rev1 ruby_rev0_box sapphire sapphire_debug sapphire_rev1 sapphire_rev0_box sapphire_rev2
ALL_BUILDS := ruby_jp ruby_jp_rev1 ruby_jp_rev0_box sapphire_jp sapphire_jp_debug sapphire_jp_rev1 sapphire_jp_rev0_box sapphire_jp_rev2
MODERN_BUILDS := $(ALL_BUILDS:%=%_modern)

# Available targets
.PHONY: all rom compare clean tidy syms libagbsyscall $(GAME_TARGETS) $(GAME_TARGETS:%=compare_%) $(GAME_TARGETS:%=%_modern)

infoshell = $(foreach line, $(shell $1 | sed "s/ /__SPACE__/g"), $(info $(subst __SPACE__, ,$(line))))

# Build tools when building the rom
# Disable dependency scanning for clean/tidy/tools
ifeq (,$(filter-out all modern compare syms,$(MAKECMDGOALS)))
$(call infoshell, $(MAKE) -f make_tools.mk)
$(call infoshell, $(MAKE) generated)
else
NODEP := 1
endif

# Disable dependency scanning when NODEP is used for quick building
ifeq ($(NODEP),)
  $(BUILD_DIR)/src/%.o:  C_FILE = $(*D)/$(*F).c
  $(BUILD_DIR)/src/%.o:  C_DEP = $(shell $(SCANINC) -I include $(C_FILE:$(BUILD_DIR)/=))
  $(BUILD_DIR)/asm/%.o:  ASM_DEP = $(shell $(SCANINC) asm/$(*F).s)
  $(BUILD_DIR)/data/%.o: ASM_DEP = $(shell $(SCANINC) data/$(*F).s)
endif

MAKEFLAGS += --no-print-directory
# Secondary expansion is required for dependency variables in object rules.
.SECONDEXPANSION:
# Clear the default suffixes
.SUFFIXES:
# Don't delete intermediate files
.SECONDARY:
# Delete files that weren't built properly
.DELETE_ON_ERROR:

# Create build subdirectories
$(shell mkdir -p $(SUBDIRS))

# Pretend rules that are actually flags defer to `make all`
modern: all
compare: all

# Other rules
rom: $(ROM)
ifeq ($(COMPARE),1)
	@$(SHA1SUM) $(BUILD_NAME).sha1
endif

syms: $(SYM)

clean: tidy
	@$(MAKE) clean -C libagbsyscall
	find sound/direct_sound_samples \( -iname '*.bin' \) -exec rm {} +
	$(RM) $(ALL_OBJECTS)
	find . \( -iname '*.1bpp' -o -iname '*.4bpp' -o -iname '*.8bpp' -o -iname '*.gbapal' -o -iname '*.lz' -o -iname '*.rl' \) -exec rm {} +
	rm -f $(MID_SUBDIR)/*.s
	rm -f data/layouts/layouts.inc data/layouts/layouts_table.inc
	rm -f data/maps/connections.inc data/maps/events.inc data/maps/groups.inc data/maps/headers.inc
	find data/maps \( -iname 'connections.inc' -o -iname 'events.inc' -o -iname 'header.inc' \) -exec rm {} +
	rm -f $(AUTO_GEN_TARGETS)

tidy:
	$(RM) $(ROM) $(ELF) $(MAP) $(SYM)
	$(RM) $(ALL_BUILDS:%=poke%{.gba,.elf,.map,.sym})
	$(RM) $(MODERN_BUILDS:%=poke%{.gba,.elf,.map,.sym})
	$(RM) -r build

$(ROM): %.gba: %.elf
	$(OBJCOPY) -O binary --gap-fill 0xFF --pad-to $(ROM_END) $< $@
	$(GBAFIX) $@ -p --silent
	@actual_size=$$(wc -c < $@); \
	if [ "$$actual_size" -ne $(ROM_SIZE_BYTES) ]; then \
		echo "Error: $@ is $$actual_size bytes; expected $(ROM_SIZE_BYTES) bytes ($(ROM_SIZE))."; \
		exit 1; \
	fi

libagbsyscall:
	@$(MAKE) -C libagbsyscall TOOLCHAIN=$(TOOLCHAIN) MODERN=$(MODERN)

%.elf: $(LD_SCRIPT) $(ALL_OBJECTS) libagbsyscall
	@echo "cd $(BUILD_DIR) && $(LD) -T $(LD_SCRIPT:$(BUILD_DIR)/%=%) -Map ../../$(MAP) -o ../../$@ <objects> <lib>"
	@cd $(BUILD_DIR) && $(LD) -T $(LD_SCRIPT:$(BUILD_DIR)/%=%) -Map ../../$(MAP) -o ../../$@ $(OBJS_REL) $(LDFLAGS)
	$(GBAFIX) $@ -t"$(TITLE)" -c$(GAME_CODE) -m$(MAKER_CODE) -r$(GAME_REVISION) --silent

$(LD_SCRIPT): $(LD_SCRIPT_SRC) $(BUILD_DIR)/sym_common.ld $(BUILD_DIR)/sym_ewram.ld $(BUILD_DIR)/sym_bss.ld
	sed -e "s#tools/#../../tools/#g" $(LD_SCRIPT_SRC) >$@
$(BUILD_DIR)/sym_%.ld: sym_%.txt
	$(CPP) -P $(CPPFLAGS) $< | sed -e "s#tools/#../../tools/#g" > $@

$(BUILD_DIR)/src/text.o: graphics/fonts/font0.1bpp graphics/fonts/font1.1bpp graphics/fonts/font3.4bpp graphics/fonts/font4.4bpp graphics/fonts/down_arrow.4bpp graphics/fonts/default.gbapal
$(BUILD_DIR)/src/slot_machine.o: \
	graphics/slot_machine/numbers/0.4bpp \
	graphics/slot_machine/numbers/1.4bpp \
	graphics/slot_machine/numbers/2.4bpp \
	graphics/slot_machine/numbers/3.4bpp \
	graphics/slot_machine/numbers/4.4bpp \
	graphics/slot_machine/numbers/5.4bpp \
	graphics/slot_machine/numbers/6.4bpp \
	graphics/slot_machine/numbers/7.4bpp \
	graphics/slot_machine/numbers/8.4bpp \
	graphics/slot_machine/numbers/9.4bpp \
	graphics/slot_machine/reel_symbols/2.4bpp \
	graphics/slot_machine/reel_symbols/3.4bpp \
	graphics/slot_machine/reel_symbols/4.4bpp \
	graphics/slot_machine/reel_symbols/5.4bpp \
	graphics/slot_machine/reel_symbols/6.4bpp \
	graphics/slot_machine/reel_symbols/7.4bpp \
	graphics/slot_machine/spr0.gbapal \
	graphics/slot_machine/spr1.gbapal \
	graphics/slot_machine/version_ruby.gbapal \
	graphics/slot_machine/version.gbapal \
	graphics/slot_machine/spr2_ruby.gbapal \
	graphics/slot_machine/spr3_ruby.gbapal \
	graphics/slot_machine/spr2_sapphire.gbapal \
	graphics/slot_machine/spr3_sapphire.gbapal \
	graphics/slot_machine/spr4.gbapal \
	graphics/slot_machine/spr5.gbapal \
	graphics/slot_machine/spr6.gbapal
$(BUILD_DIR)/src/text_window.o: \
	graphics/text_window/1.4bpp graphics/text_window/2.4bpp \
	graphics/text_window/3.4bpp graphics/text_window/4.4bpp \
	graphics/text_window/5.4bpp graphics/text_window/6.4bpp \
	graphics/text_window/7.4bpp graphics/text_window/8.4bpp \
	graphics/text_window/9.4bpp graphics/text_window/10.4bpp \
	graphics/text_window/11.4bpp graphics/text_window/12.4bpp \
	graphics/text_window/13.4bpp graphics/text_window/14.4bpp \
	graphics/text_window/15.4bpp graphics/text_window/16.4bpp \
	graphics/text_window/17.4bpp graphics/text_window/18.4bpp \
	graphics/text_window/19.4bpp graphics/text_window/20.4bpp \
	graphics/text_window/1.gbapal graphics/text_window/2.gbapal \
	graphics/text_window/3.gbapal graphics/text_window/4.gbapal \
	graphics/text_window/5.gbapal graphics/text_window/6.gbapal \
	graphics/text_window/7.gbapal graphics/text_window/8.gbapal \
	graphics/text_window/9.gbapal graphics/text_window/10.gbapal \
	graphics/text_window/11.gbapal graphics/text_window/12.gbapal \
	graphics/text_window/13.gbapal graphics/text_window/14.gbapal \
	graphics/text_window/15.gbapal graphics/text_window/16.gbapal \
	graphics/text_window/17.gbapal graphics/text_window/18.gbapal \
	graphics/text_window/19.gbapal graphics/text_window/20.gbapal \
	graphics/text_window/message_box.4bpp

$(C_OBJECTS): $(BUILD_DIR)/%.o: %.c $$(C_DEP)
	@echo "$(CC1) <flags> -o $@ $<"
	@$(CPP) $(CPPFLAGS) $< -o $(BUILD_DIR)/$*.i
	@$(PREPROC) $(BUILD_DIR)/$*.i charmap.txt | $(CC1) $(CC1FLAGS) -o $(BUILD_DIR)/$*.s
	@printf ".text\n\t.align\t2, 0\n" >> $(BUILD_DIR)/$*.s
	@$(AS) $(ASFLAGS) -W -o $@ $(BUILD_DIR)/$*.s

# Only .s files in data need preproc
$(BUILD_DIR)/data/%.o: data/%.s $$(ASM_DEP)
	@echo "$(AS) <flags> -o $@ $<"
	@$(PREPROC) $< charmap.txt | $(CPP) -I include | $(PREPROC) -ie $< charmap.txt | $(AS) $(ASFLAGS) -o $@

$(BUILD_DIR)/%.o: %.s $$(ASM_DEP)
	@echo "$(AS) <flags> -o $@ $<"
	@$(AS) $(ASFLAGS) $< -o $@

# "friendly" target names for convenience sake
ruby:              ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=0
ruby_rev1:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=1
ruby_rev0_box:     ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=0 POKEMON_BOX=1

sapphire:          ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=0
sapphire_debug:    ; @$(MAKE) GAME_VERSION=SAPPHIRE DEBUG=1
sapphire_rev1:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=1
sapphire_rev0_box: ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=0 POKEMON_BOX=1
sapphire_rev2:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=2

modern:                   ; @$(MAKE) GAME_VERSION=SAPPHIRE MODERN=1
ruby_modern:              ; @$(MAKE) GAME_VERSION=RUBY MODERN=1
ruby_rev1_modern:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=1 MODERN=1
ruby_rev0_box_modern:     ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=0 POKEMON_BOX=1 MODERN=1

sapphire_modern:          ; @$(MAKE) GAME_VERSION=SAPPHIRE MODERN=1
sapphire_debug_modern:    ; @$(MAKE) GAME_VERSION=SAPPHIRE DEBUG=1 MODERN=1
sapphire_rev1_modern:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=1 MODERN=1
sapphire_rev0_box_modern: ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=0 POKEMON_BOX=1 MODERN=1
sapphire_rev2_modern:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=2 MODERN=1

compare_ruby:              ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=0 COMPARE=1
compare_ruby_rev1:         ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=1 COMPARE=1
compare_ruby_rev0_box:     ; @$(MAKE) GAME_VERSION=RUBY GAME_REVISION=0 POKEMON_BOX=1 COMPARE=1

compare_sapphire:          ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=0 COMPARE=1
compare_sapphire_debug:    ; @$(MAKE) GAME_VERSION=SAPPHIRE DEBUG=1 COMPARE=1
compare_sapphire_rev1:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=1 COMPARE=1
compare_sapphire_rev0_box: ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=0 POKEMON_BOX=1 COMPARE=1
compare_sapphire_rev2:     ; @$(MAKE) GAME_VERSION=SAPPHIRE GAME_REVISION=2 COMPARE=1


include audio_rules.mk

#### Graphics Rules ####

GFX_OPTS :=

include castform.mk
include tilesets.mk
include fonts.mk
include misc.mk
include spritesheet_rules.mk
include map_data_rules.mk
include json_data_rules.mk

generated: $(AUTO_GEN_TARGETS)

FIXED_PALETTE_TARGETS := \
	graphics/trainer_card/trainer_card_0star_fixed.gbapal \
	graphics/trainer_card/trainer_card_1star_fixed.gbapal \
	graphics/trainer_card/trainer_card_2star_fixed.gbapal \
	graphics/trainer_card/trainer_card_3star_fixed.gbapal \
	graphics/trainer_card/trainer_card_4star_fixed.gbapal \
	graphics/pokemon_storage/pss_menu2_fixed.gbapal \
	graphics/pokemon_storage/hand_cursor_alt_fixed2.gbapal

graphics/trainer_card/trainer_card_%star_fixed.gbapal: GFX_OPTS := -num_colors 48
graphics/pokemon_storage/%_fixed.gbapal: GFX_OPTS := -num_colors 16
graphics/pokemon_storage/hand_cursor_alt_fixed2.gbapal: GFX_OPTS := -num_colors 16

graphics/trainer_card/trainer_card_0star_fixed.gbapal: PALETTE_ALPHA_INDEXES := 0 1 2 3 4 5 6 7 9 10 12 13 28 29 32 33 34 35 36 37 38 39 40 41 42 43 44 45
graphics/trainer_card/trainer_card_1star_fixed.gbapal: PALETTE_ALPHA_INDEXES := 0 1 2 3 4 5 6 7 10 12 13 28 29 32 33 34 35 36 37 38 39 40 41 42 43 44 45
graphics/trainer_card/trainer_card_2star_fixed.gbapal: PALETTE_ALPHA_INDEXES := 0 1 2 5 6 7 9 12 13 28 29 32 33 34 35 36 37 38 39 40 41 42 43 44 45
graphics/trainer_card/trainer_card_3star_fixed.gbapal: PALETTE_ALPHA_INDEXES := 0 1 2 3 5 6 7 9 10 12 13 28 29 32 33 34 35 36 37 38 39 40 41 42 43 44 45
graphics/trainer_card/trainer_card_4star_fixed.gbapal: PALETTE_ALPHA_INDEXES := 0 1 2 3 4 5 6 7 9 12 13 28 29 32 33 34 35 36 37 38 39 40 41 42 43 44 45
graphics/pokemon_storage/pss_menu2_fixed.gbapal: PALETTE_ALPHA_INDEXES := 0 10 14
graphics/pokemon_storage/hand_cursor_alt_fixed2.gbapal: PALETTE_ALPHA_INDEXES := 1 2 3 12 15

$(FIXED_PALETTE_TARGETS): %.gbapal: %.pal
	$(GBAGFX) $< $@ $(GFX_OPTS)
	$(PERL) -e 'use strict; use warnings; open(my $$fh, "+<", $$ARGV[0]) or die qq($$ARGV[0]: $$!); binmode $$fh; for my $$i (@ARGV[1..$$#ARGV]) { seek($$fh, 2 * $$i, 0); read($$fh, my $$value, 2) == 2 or die qq(read: $$!); $$value = pack("v", unpack("v", $$value) | 0x8000); seek($$fh, 2 * $$i, 0); print $$fh $$value; } close $$fh;' $@ $(PALETTE_ALPHA_INDEXES)

%.1bpp:   %.png ; $(GBAGFX) $< $@ $(GFX_OPTS)
%.4bpp:   %.png ; $(GBAGFX) $< $@ $(GFX_OPTS)
%.8bpp:   %.png ; $(GBAGFX) $< $@ $(GFX_OPTS)
%.gbapal: %.pal ; $(GBAGFX) $< $@ $(GFX_OPTS)
%.gbapal: %.png ; $(GBAGFX) $< $@ $(GFX_OPTS)
%.lz:     %     ; $(GBAGFX) $< $@ $(GFX_OPTS)
%.rl:     %     ; $(GBAGFX) $< $@ $(GFX_OPTS)

###################
### Symbol file ###
###################

$(SYM): $(ELF)
	$(OBJDUMP) -t $< | sort -u | grep -E "^0[2389]" | $(PERL) -p -e 's/^(\w{8}) (\w).{6} \S+\t(\w{8}) (\S+)$$/\1 \2 \3 \4/g' > $@
