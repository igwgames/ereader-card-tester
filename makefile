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

sav : $(TARGET)-us.sav $(TARGET)-jp.sav

# E-Reader Dot Code Strip

bmp : $(TARGET)-us.bmp $(TARGET)-jp.bmp

$(TARGET)-us.bmp: build-us/$(TARGET).vpk
	$(NEDCMAKE) -i $< -o build-us/"$(TARGET)-us" -type 2 -bin -fill 1 -save 1 -region 1
	$(NEDCENC) -i build-us/$(TARGET)-us.*.bin -o build-us/"$(TARGET)-us.raw"
	$(NEDCBMP) -i build-us/"$(TARGET)-us.raw" -o "$(TARGET)-us"

$(TARGET)-jp.bmp: build-jp/$(TARGET).vpk
	$(NEDCMAKE) -i $< -o build-jp/"$(TARGET)-jp" -type 2 -bin -fill 1 -save 1 -region 2
	$(NEDCENC) -i build-jp/$(TARGET)-jp.*.bin -o build-jp/"$(TARGET)-jp.raw"
	$(NEDCBMP) -i build-jp/"$(TARGET)-jp.raw" -o "$(TARGET)-jp"


$(TARGET)-us.sav : build-us/$(TARGET).vpk
	$(NESAV) -i $< -o "$@" -type 2 -name $(NAME)
$(TARGET)-jp.sav : build-jp/$(TARGET).vpk
	$(NESAV) -i $< -o "$@" -type 2 -name $(NAME)

# E-Reader Save Data

build-us/$(TARGET).vpk : build-us/$(TARGET).bin
	$(NEVPK) -i "$<" -o "$@" -c -level 0
build-jp/$(TARGET).vpk : build-jp/$(TARGET).bin
	$(NEVPK) -i "$<" -o "$@" -c -level 0

# GBA Binary

build-us/$(TARGET).bin : build-us/$(TARGET).elf
	$(OBJCOPY) -O binary "$<" "$@"
build-jp/$(TARGET).bin : build-jp/$(TARGET).elf
	$(OBJCOPY) -O binary "$<" "$@"

build-us/$(TARGET).elf : build-us/crt0.o build-us/$(TARGET).o ../../lib/ereader.ld
	$(LD) build-us/crt0.o build-us/$(TARGET).o  -L $(PATH_LIB_GCC) -T ../../lib/ereader.ld -O3 -o "$@"
build-jp/$(TARGET).elf : build-jp/crt0.o build-jp/$(TARGET).o ../../lib/ereader.ld
	$(LD) build-jp/crt0.o build-jp/$(TARGET).o  -L $(PATH_LIB_GCC) -T ../../lib/ereader.ld -O3 -o "$@"

build-us/$(TARGET).o : $(TARGET).c gfx/gfx.c
	$(GCC) -I ../../lib -mthumb -c -Oz -fno-jump-tables -o "$@" "$<"

build-jp/$(TARGET).o : $(TARGET).c gfx/gfx.c
	$(GCC) -D IS_JAPAN=1 -I ../../lib -mthumb -c -Oz -fno-jump-tables -o "$@" "$<"

build-us/crt0.o : ../../lib/crt0.s
	$(AS) -o "$@" "$<"

build-jp/crt0.o : ../../lib/crt0.s
	$(AS) -o "$@" "$<"


gba: card-tester-us.bmp
	ls -lah build-us/$(TARGET)*.bin
	ls -la build-us/$(TARGET)*.bin
	../../tools/mgba/mgba.exe "../../tools/mgba/e-Reader (USA).gba" $(addprefix --ecard ,$(wildcard ./build-us/card-tester-us*.bin))

gba-jp: card-tester-jp.bmp
	ls -lah build-jp/$(TARGET)*.bin
	ls -la build-jp/$(TARGET)*.bin
	../../tools/mgba/mgba.exe "../../tools/mgba/Card e-Reader+ (Japan).gba" $(addprefix --ecard ,$(wildcard ./build-jp/card-tester-jp*.bin))


# Graphics
# gfx/gfx.c : gfx/*.png
# 	grit gfx/*.tga -gu8 -gB4 -ftc -fh! -pS -fa -ogfx/gfx
# 	grit gfx/*.png -pu8 -gu8 -gB1 -ftc -fh! -pS -fa -pT1 -p! -ogfx/gfx
gfx/gfx.c:
	touch gfx/gfx.c

card-tester.zip: card-tester-jp.bmp card-tester-us.bmp card-art/raw-dotcodes.pdf card-art/card-tester.pdf
	rm -rf card-tester.zip && zip -j card-tester.zip card-tester-jp.bmp card-tester-us.bmp card-art/card-tester.pdf

clean :
	rm -f build-us/*.o
	rm -f build-us/*.bin
	rm -f build-us/*.elf
	rm -f build-us/*.raw
	rm -f build-us/*.vpk
	rm -f build-jp/*.o
	rm -f build-jp/*.bin
	rm -f build-jp/*.elf
	rm -f build-jp/*.raw
	rm -f build-jp/*.vpk
	rm -f gfx/*.gfx gfx/*.pal gfx/*.c  gfx/*.h
	rm -f *.bmp *.sav
