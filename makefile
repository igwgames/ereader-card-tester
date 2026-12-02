PATH = /bin:$(DEVKITARM)/bin:../../bin:/opt/devkitpro/tools/bin

PATH_LIB_GCC = $DEVKITARM/arm-none-eabi/lib/thumb

# name of application
NAME = "Scan Test"
TARGET = card-tester

# convert graphics
GFX2GBA  = gfx2gba
B2X      = b2x

# assemble and link
PREFIX  := arm-none-eabi-
GCC      = $(PREFIX)gcc
AS       = $(PREFIX)as
LD       = $(PREFIX)ld
OBJCOPY  = $(PREFIX)objcopy

# e-reader tools
NEVPK    = nevpk
NEDCMAKE = nedcmake
NEDCENC  = nedcenc
NEDCBMP  = raw2bmp
NESAV    = neflmake

all : sav bmp

sav : $(TARGET).sav

# E-Reader Dot Code Strip

bmp : build/$(TARGET).vpk
	$(NEDCMAKE) -i $< -o build/"$(TARGET)-us" -type 2 -bin -fill 1 -save 1 -region 1
	$(NEDCENC) -i build/$(TARGET)-us.*.bin -o build/"$(TARGET)-us.raw"
	$(NEDCBMP) -i build/"$(TARGET)-us.raw" -o "$(TARGET)-us"
	$(NEDCMAKE) -i $< -o build/"$(TARGET)-jp" -type 2 -bin -fill 1 -save 1 -region 2
	$(NEDCENC) -i build/$(TARGET)-jp.*.bin -o build/"$(TARGET)-jp.raw"
	$(NEDCBMP) -i build/"$(TARGET)-jp.raw" -o "$(TARGET)-jp"


$(TARGET).sav : build/$(TARGET).vpk
	$(NESAV) -i $< -o "$@" -type 2 -name $(NAME)

# E-Reader Save Data

build/$(TARGET).vpk : build/$(TARGET).bin
	$(NEVPK) -i "$<" -o "$@" -c -level 0

# GBA Binary

build/$(TARGET).bin : build/$(TARGET).elf
	$(OBJCOPY) -O binary "$<" "$@"

build/$(TARGET).elf : build/crt0.o build/$(TARGET).o ../../lib/ereader.ld
	$(LD) build/crt0.o build/$(TARGET).o  -L $(PATH_LIB_GCC) -T ../../lib/ereader.ld -O3 -o "$@"

build/$(TARGET).o : $(TARGET).c gfx/gfx.c
	$(GCC) -I ../../lib -mthumb -c -Oz -fno-jump-tables -o "$@" "$<"

build/crt0.o : ../../lib/crt0.s
	$(AS) -o "$@" "$<"

gba: build/$(TARGET).bin
	ls -lah build/$(TARGET)*.bin
	ls -la build/$(TARGET)*.bin
	../../tools/mgba/mgba.exe "../../tools/mgba/e-Reader (USA).gba" $(addprefix --ecard ,$(wildcard ./build/card-tester-us*.bin))


# Graphics
# gfx/gfx.c : gfx/*.png
# 	grit gfx/*.tga -gu8 -gB4 -ftc -fh! -pS -fa -ogfx/gfx
# 	grit gfx/*.png -pu8 -gu8 -gB1 -ftc -fh! -pS -fa -pT1 -p! -ogfx/gfx
gfx/gfx.c:
	touch gfx/gfx.c

card-tester.zip: card-tester-jp.bmp card-tester-us.bmp card-art/raw-dotcodes.pdf card-art/card-tester.pdf

clean :
	rm -f build/*.o
	rm -f build/*.bin
	rm -f build/*.elf
	rm -f build/*.raw
	rm -f build/*.vpk
	rm -f gfx/*.gfx gfx/*.pal gfx/*.c  gfx/*.h
	rm -f *.bmp *.sav
