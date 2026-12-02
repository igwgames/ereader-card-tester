# e-Reader Scan Tester

![preview](./gh-images/demo.png)

Use this to test scanning your custom-made cards to make sure they work, and match an existing known
good card.

Load this card, up, then you'll be able to scan cards and see a checksum of the card's data. If you have
multiple of the same card to scan, the UI will notify you with graphics and sound that the checksum of
the current card matches previous cards.

This works with both US and Japanese e-Readers, and either one can test cards for either other one. (So a
US e-Reader can be used to verify checksums on Japanese e-Reader cards!)

## Building
As long as you have properly setup the build environment in the way this repo expects and have sourced the DevKitPro resources you should be able to just run `make` to build the `SAV`(Flash Saved Game) and `BMP`(Dot Code Strip).

## Usage
Depending on which built file you want to use there are different ways to run the tool.

### On a real e-Reader

There is a 600 dpi PDF in the `release` folder - print it on photo paper, centered if using larger than 4x6,
then carefully cut on the marked cut lines. You can now use this with both JP and EN e-Readers.

### BMP
The `card-tester.bmp` is the Dot Code strip that would be printed on a physical card. The emulator *mGBA* can read these files directly to simulate swiping cards. This program isn't very big and only requires one strip, larger programs can be spread across multiple cards though.


### Built-in

Run `make gba` to test using mgba with the generated US card raws. (You'll have to put mgba in a folder in tools)