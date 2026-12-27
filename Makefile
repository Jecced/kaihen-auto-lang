TARGET := AutoLang
PREFIX := $(DEVKITPRO)/devkitA64/bin/aarch64-none-elf-
SDK := $(DEVKITPRO)/portlibs/switch2
NX := $(DEVKITPRO)/libounce
WARN := -Wall -Wextra -Werror
ifneq ($(DEVKITPRO),)
include $(NX)/switch2_cpu.mk
endif
ARCH := $(SWITCH2_CPU) -mtp=soft -fPIE
FLAGS := $(ARCH) -std=gnu11 -O2 $(WARN) -ffunction-sections -fdata-sections \
         -D__SWITCH__ -D__SWITCH2__ -isystem $(SDK)/include -isystem $(NX)/include

.PHONY: all test package
all: build/$(TARGET).nso

build:
	mkdir -p $@

build/$(TARGET).elf: main.c Makefile | build
	@test -n "$(DEVKITPRO)" || (echo "请先设置 DEVKITPRO"; exit 1)
	$(PREFIX)gcc $(FLAGS) -specs=$(NX)/switch.specs -Wl,--gc-sections,-Map=build/$(TARGET).map \
	  $< -L$(SDK)/lib -L$(NX)/lib -lkaihen_plugin -lounce_core -o $@

build/$(TARGET).nso: build/$(TARGET).elf
	$(DEVKITPRO)/tools/bin/elf2nso $< $@

test: | build
	$(CC) -std=c11 $(WARN) -O2 test.c -o build/test
	./build/test

package: all test
	python3 package.py
