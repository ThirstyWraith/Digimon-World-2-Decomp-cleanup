# GNU Make 4.3+. Compiler recipes are explicit; no Bash/MSYS/WSL is required.
.DEFAULT_GOAL := all
.DELETE_ON_ERROR:
.SUFFIXES:
.SECONDARY:
-include local.mk

PYTHON ?= python
VERIFY ?= 1
MODERN_GCC ?=
ASSET_OVERRIDES ?= asset-overrides
DISC_TABLES ?=
UNIT ?= stag3000
OBJDIFF ?= objdiff-cli

ifeq ($(OS),Windows_NT)
HOST := windows
EXE := .exe
NULL := NUL
mkdir = if not exist "$(subst /,\,$(1))" mkdir "$(subst /,\,$(1))"
clean_dir = if exist "$(subst /,\,$(1))" rmdir /s /q "$(subst /,\,$(1))"
else
HOST := $(if $(filter Darwin,$(shell uname -s)),macos,linux)
NULL := /dev/null
mkdir = mkdir -p "$(1)"
clean_dir = rm -rf "$(1)"
endif

ifneq ($(strip $(MODERN_GCC)),)
DW2_BINUTILS ?= $(filter-out ./,$(dir $(MODERN_GCC)))
DW2_CROSS ?= $(patsubst %gcc$(EXE),%,$(notdir $(MODERN_GCC)))
else
DW2_BINUTILS ?= $(if $(wildcard local/binutils/bin/mips-linux-gnu-as),local/binutils/bin,tools/$(HOST)/binutils)
DW2_CROSS ?= mips-linux-gnu-
endif
TOOL_PREFIX := $(if $(DW2_BINUTILS),$(patsubst %/,%,$(DW2_BINUTILS))/)$(DW2_CROSS)
AS := $(TOOL_PREFIX)as$(EXE)
LD := $(TOOL_PREFIX)ld$(EXE)
OBJCOPY := $(TOOL_PREFIX)objcopy$(EXE)
OBJDUMP := $(TOOL_PREFIX)objdump$(EXE)
PSX_CPP := $(or $(DW2_CPP),$(if $(filter windows,$(HOST)),tools/windows/gcc-win/bin/gcc.exe,cpp))
CC1 := $(or $(DW2_CC1),$(if $(filter windows,$(HOST)),tools/windows/gcc-psx/CC1PSX.EXE,tools/$(HOST)/gcc-2.8.1-psx/cc1))

# Preserve source line markers for compiler diagnostics and objdiff.
CPPFLAGS := -E -undef -nostdinc -D_LANGUAGE_C -DVER_USA -Iinclude
CC1FLAGS := -O2 -mips1 -mcpu=3000 -w -funsigned-char -fpeephole -ffunction-cse \
            -fpcc-struct-return -fcommon -msoft-float -mgas -fgnu-linker -gcoff -quiet
ASFLAGS := -EL -march=r3000 -mtune=r3000 -no-pad-sections -G0 -Iinclude
MASPSX_FLAGS := -EL -march=r3000 -mtune=r3000 -no-pad-sections -Iinclude
MODERN_FLAGS := -S -std=gnu89 -Os -march=r3000 -mabi=32 -msoft-float -mno-abicalls \
                -fno-pic -G0 -funsigned-char -fcommon -fno-zero-initialized-in-bss \
                -fno-toplevel-reorder -fno-merge-constants -fno-strict-aliasing -fwrapv \
                -fno-asynchronous-unwind-tables -fno-unwind-tables \
                -DNON_MATCHING -D_LANGUAGE_C -DVER_USA -Iinclude
DEPFLAGS = -MMD -MP -MF $(basename $@).h.d -MT $@
G := 0
ASPSX_VERSION = $(if $(filter 0,$(G)),2.77,2.81)
build/USA/src/main/%: G := 8
$(addprefix build/USA/src/main/,$(addsuffix .c.%,digilist digistatus techlist spawnlist winframe sound text gpu fade ot primbuf texslot parts digibase)): G := 4
build/USA/src/main/psyq.c.% build/USA/src/main/156C.c.%: G := 0
build/USA/src/main/12550.c.%: CC1_EXTRA := -fno-cse-skip-blocks -fno-strength-reduce
build/USA/src/stag1000/stag1000_tail.c.%: CC1_EXTRA := -mno-split-addresses
ifneq ($(strip $(MODERN_GCC)),)
ASFLAGS += -msoft-float -O0
endif
STRICT := $(if $(filter 0,$(VERIFY)),,$(if $(strip $(MODERN_GCC) $(DISC_TABLES)),,1))

OVERLAY_PAIRS := stag0000:STAG0000 stag1000:STAG1000 stag1100:STAG1100 stag2000:STAG2000 stag3000:STAG3000 stag3500:STAG3500 stag4000:STAG4000
OVERLAYS := $(foreach p,$(OVERLAY_PAIRS),$(word 1,$(subst :, ,$(p))))
C_SOURCES := $(wildcard src/*/*.c)
# Game rodata is emitted by C; only STAG1000's library rodata needs assembly.
ASM_SOURCES := $(filter-out %_rodata.rodata.s,$(wildcard asm/USA/*/*.s asm/USA/*/data/*.s)) \
               asm/USA/stag1000/data/stag1000_rodata.rodata.s
OBJECTS := $(addprefix build/USA/,$(addsuffix .o,$(C_SOURCES) $(ASM_SOURCES)))
C_OBJECTS := $(addprefix build/USA/,$(addsuffix .o,$(C_SOURCES)))
C_STAGES := $(C_OBJECTS:.o=.i) $(C_OBJECTS:.o=.s) $(C_OBJECTS:.o=.expanded.s) $(C_OBJECTS:.o=.filtered.s)
OUTPUTS := build/USA/out/SLUS_011.93 $(foreach p,$(OVERLAY_PAIRS),build/USA/out/$(word 2,$(subst :, ,$(p))).PRO)
MASPSX := tools/maspsx/maspsx.py
MASPSX_SOURCES := $(wildcard tools/maspsx/*.py tools/maspsx/maspsx/*.py)
BUILD_CONFIGURATION := $(PSX_CPP)|$(CC1)|$(MODERN_GCC)|$(AS)|$(CPPFLAGS)|$(CC1FLAGS)|$(MODERN_FLAGS)|$(ASFLAGS)

.PHONY: all objects compare expected objdiff report split clean help FORCE diagnose
all: $(OUTPUTS) build/USA/game.sym
ifneq ($(STRICT),)
	@"$(PYTHON)" tools/build_data.py compare
endif
objects: $(OBJECTS)
compare: $(OUTPUTS)
	@"$(PYTHON)" tools/build_data.py compare

# Configuration files only change when their contents change. Make owns flags.
build/USA/:
	@$(call mkdir,$@)
DIRECTORIES := $(sort $(dir $(OBJECTS) $(OUTPUTS)))
$(DIRECTORIES):
	@$(call mkdir,$@)
$(foreach target,$(OBJECTS) $(C_STAGES) $(OUTPUTS),$(eval $(target): | $(dir $(target))))
build/USA/config.mk: FORCE | build/USA/
	$(file >$@.tmp,$(BUILD_CONFIGURATION))
	@"$(PYTHON)" tools/build_data.py replace "$@.tmp" "$@"
build/USA/tables-config.mk: FORCE | build/USA/
	$(file >$@.tmp,$(DISC_TABLES))
	@"$(PYTHON)" tools/build_data.py replace "$@.tmp" "$@"
build/USA/image-config.mk: FORCE | build/USA/
	$(file >$@.tmp,$(STRICT))
	@"$(PYTHON)" tools/build_data.py replace "$@.tmp" "$@"

# Extraction rules are data declarations, kept separate from compiler flags.
define extract
$(1): FORCE configs/USA/assets.mk tools/build_data.py
	@"$(PYTHON)" tools/build_data.py extract "$$@" "$(2)" $(3) $(4) --tables "$(DISC_TABLES)" --overrides "$(ASSET_OVERRIDES)"
ASSETS += $(1)
endef
include configs/USA/assets.mk
assets/main/cd_file_lba.bin assets/main/cd_file_sectors.bin: build/USA/tables-config.mk
ifneq ($(strip $(DISC_TABLES)),)
assets/main/cd_file_lba.bin: $(DISC_TABLES)/cd_file_lba.bin
assets/main/cd_file_sectors.bin: $(DISC_TABLES)/cd_file_sectors.bin
endif
include/file_ids.h: configs/USA/files.csv tools/file_ids.py
	@"$(PYTHON)" tools/file_ids.py
$(OBJECTS) $(C_STAGES): Makefile build/USA/config.mk $(wildcard $(CC1) $(PSX_CPP) $(MODERN_GCC) $(AS)) | $(ASSETS) include/file_ids.h

ifeq ($(strip $(MODERN_GCC)),)
build/USA/src/%.c.i: src/%.c
	"$(PSX_CPP)" $(CPPFLAGS) $(DEPFLAGS) -o "$@" "$<"
build/USA/src/%.c.s: build/USA/src/%.c.i
	"$(CC1)" $(CC1FLAGS) $(CC1_EXTRA) -G$(G) -o "$@" "$<"
build/USA/src/%.c.expanded.s: build/USA/src/%.c.s $(MASPSX_SOURCES)
	"$(PYTHON)" $(MASPSX) --aspsx-version=$(ASPSX_VERSION) $(MASPSX_FLAGS) -G$(G) "$<" < $(NULL) > "$@"
build/USA/src/%.c.filtered.s: build/USA/src/%.c.expanded.s tools/remove_sections.py
	"$(PYTHON)" tools/remove_sections.py < "$<" > "$@"
else
build/USA/src/%.c.s: src/%.c
	"$(MODERN_GCC)" $(MODERN_FLAGS) $(DEPFLAGS) "$<" -o "$@"
build/USA/src/%.c.filtered.s: build/USA/src/%.c.s tools/build_data.py
	"$(PYTHON)" tools/build_data.py commons "$<" "$@" "src/$*.c"
endif
build/USA/src/%.c.o: build/USA/src/%.c.filtered.s
	"$(AS)" $(ASFLAGS) -MD "$(@:.o=.a.d)" -o "$@" "$<"
build/USA/asm/%.s.o: asm/%.s
	"$(PSX_CPP)" -E -P -undef -nostdinc -x assembler-with-cpp -Iinclude $(DEPFLAGS) -o "$(@:.o=.pp.s)" "$<"
	"$(AS)" $(ASFLAGS) -O0 -MD "$(@:.o=.a.d)" -o "$@" "$(@:.o=.pp.s)"

# One link resolves main/overlay references together. NOCROSSREFS in game.ld
# rejects direct references between overlay members. Only the selected sections
# are copied to each image; the combined ELF is never loaded as a whole.
build/USA/game.ld: linkers/USA/game.ld linkers/USA/main.ld $(addprefix linkers/USA/,$(addsuffix .ld,$(OVERLAYS))) | build/USA/
	"$(PSX_CPP)" -E -P -undef -nostdinc -x c "$<" -o "$@"
build/USA/game.elf build/USA/game.sym &: $(OBJECTS) build/USA/game.ld $(wildcard $(LD) $(OBJDUMP))
	"$(LD)" -EL -T build/USA/game.ld -Map build/USA/game.map -o build/USA/game.elf --no-check-sections
	"$(OBJDUMP)" -t build/USA/game.elf > build/USA/game.sym

build/USA/out/SLUS_011.93: build/USA/game.elf build/USA/game.sym build/USA/image-config.mk tools/build_data.py $(wildcard $(OBJCOPY))
	"$(OBJCOPY)" --only-section=.header --only-section=.main -O binary "$<" "$@"
	@"$(PYTHON)" tools/build_data.py image main "$@" build/USA/game.sym

define overlay_image
build/USA/out/$(2).PRO: build/USA/game.elf build/USA/game.sym build/USA/image-config.mk tools/build_data.py $(wildcard $(OBJCOPY))
	"$(OBJCOPY)" --only-section=.$(1) -O binary "$$<" "$$@"
	@"$(PYTHON)" tools/build_data.py image $(1) "$$@" build/USA/game.sym $(if $(STRICT),--retail)
endef
$(foreach pair,$(OVERLAY_PAIRS),$(eval $(call overlay_image,$(word 1,$(subst :, ,$(pair))),$(word 2,$(subst :, ,$(pair))))))

-include $(OBJECTS:.o=.h.d) $(OBJECTS:.o=.a.d)

# Optional development commands, separate from ordinary compilation.
expected: compare
	@"$(PYTHON)" tools/objdiff/gen_objdiff_json.py --snapshot
objdiff:
	@"$(PYTHON)" tools/objdiff/gen_objdiff_json.py
report: objdiff | build/USA/
	"$(OBJDIFF)" report generate > build/USA/report.json
split:
	"$(PYTHON)" -m splat split configs/USA/$(if $(filter main,$(UNIT)),SLUS_011.93,$(UNIT)).yaml
# Used by rename_field.py to collect compiler diagnostics with source locations.
diagnose: | build/USA/ include/file_ids.h
	"$(PSX_CPP)" $(CPPFLAGS) $(CPP_EXTRA) -o build/USA/diagnostic.i "$(SOURCE)"
	"$(CC1)" $(CC1FLAGS) -G0 -o build/USA/diagnostic.s build/USA/diagnostic.i
clean:
	@echo Cleaning build/USA/ - removing compiled objects, intermediates and game images.
	@$(call clean_dir,build/USA)
	@echo Clean complete. Disc builds, extracted assets and expected references are kept.
help:
	@echo make -j4 / make objects -j4 / make VERIFY=0
	@echo make compare / make expected / make objdiff / make split UNIT=stag3000
	@echo make MODERN_GCC=path / make clean

# Used by isolated disc builds to resolve the same matching tools as this tree.
.PHONY: print-toolchain
print-toolchain:
	@echo "DW2_BINUTILS=$(if $(DW2_BINUTILS),$(abspath $(DW2_BINUTILS)))"
	@echo "DW2_CC1=$(abspath $(CC1))"
