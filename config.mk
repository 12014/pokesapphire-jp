### Build Configuration ###

# Default variables
GAME_REVISION ?= 0
GAME_LANGUAGE ?= JAPANESE
DEBUG         ?= 0
MODERN        ?= 0
COMPARE       ?= 0

# For gbafix
MAKER_CODE  := 01

BUILD_NAME := sapphire
TITLE      := POKEMON SAPP
GAME_CODE  := AXP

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
ifeq ($(GAME_REVISION), 2)
  BUILD_NAME := $(BUILD_NAME)_rev2
else
  $(error unknown revision $(GAME_REVISION))
endif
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

