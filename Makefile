ifeq ($(strip $(DEVKITARM)),)
$(error "Please set DEVKITARM in your environment. Install devkitPro/devkitARM.")
endif

TARGET := N642CTR
BUILD := build
SOURCES := source
INCLUDES :=

CXXFILES := $(SOURCES)/translator.cpp $(SOURCES)/rom_loader.cpp $(SOURCES)/3ds_main.cpp
CFILES :=
SFILES :=
DATA :=
GRAPHICS :=

ARCH := -march=armv6k -mtune=mpcore -mfloat-abi=soft
CFLAGS := -g -Wall -Wextra -O2 -mword-relocations $(ARCH)
CXXFLAGS := $(CFLAGS) -std=gnu++17 -fno-rtti -fno-exceptions
LDFLAGS := -specs=3dsx.specs

LIBS := -lctru
LIBDIRS :=

.PHONY: all clean

include $(DEVKITARM)/3ds_rules
