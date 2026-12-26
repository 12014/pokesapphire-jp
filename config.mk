### Build Configuration ###

# Default variables
GAME_VERSION  ?= SAPPHIRE
GAME_REVISION ?= 0
GAME_LANGUAGE ?= JAPANESE
POKEMON_BOX   ?= 0
DEBUG         ?= 0
MODERN        ?= 0
COMPARE       ?= 0

# For gbafix
MAKER_CODE  := 01

# Version
ifeq ($(GAME_VERSION), RUBY)
  BUILD_NAME := ruby
  TITLE      := POKEMON RUBY
  GAME_CODE  := AXV
else
ifeq ($(GAME_VERSION), SAPPHIRE)
  BUILD_NAME := sapphire
  TITLE      := POKEMON SAPP
  GAME_CODE  := AXP
else
  $(error unknown version $(GAME_VERSION))
endif
endif

MAP_VERSION := $(BUILD_NAME)

# Language
ifeq ($(GAME_LANGUAGE), JAPANESE)
  BUILD_NAME := $(BUILD_NAME)_jp
  GAME_CODE  := $(GAME_CODE)J
else
  $(error unknown language $(GAME_LANGUAGE))
endif

# Revision
ifeq ($(GAME_REVISION), 0)
  BUILD_NAME := $(BUILD_NAME)
else
ifeq ($(GAME_REVISION), 1)
  BUILD_NAME := $(BUILD_NAME)_rev1
else
ifeq ($(GAME_REVISION), 2)
  BUILD_NAME := $(BUILD_NAME)_rev2
else
  $(error unknown revision $(GAME_REVISION))
endif
endif
endif

# Pokémon Box uses the Japanese revision 0 header.
ifeq ($(POKEMON_BOX), 1)
ifneq ($(GAME_REVISION), 0)
  $(error Pokémon Box requires GAME_REVISION=0)
endif
  BUILD_NAME := $(BUILD_NAME)_rev0_box
else ifneq ($(POKEMON_BOX), 0)
  $(error unknown POKEMON_BOX value $(POKEMON_BOX))
endif

# Debug
ifeq ($(DEBUG), 1)
  BUILD_NAME := $(BUILD_NAME)_debug
endif

# Modern GCC
ifeq ($(MODERN), 0)
  BUILD_NAME := $(BUILD_NAME)
else
  BUILD_NAME := $(BUILD_NAME)_modern
endif

