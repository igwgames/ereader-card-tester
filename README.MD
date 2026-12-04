# e-Reader Card Scan Tester

[![preview](./gh-images/demo.png)](https://github.com/igwgames/ereader-card-tester/releases)

This is a tool to help you quickly verify your e-Reader cards on-device without having to boot your
game/app!

Use this to test scanning your custom-made cards to make sure they work, and match an existing known
good card.

Scan this card, up, then you'll be able to scan cards and see a checksum of the card's data. If you have
multiple of the same card to scan, the UI will notify you with graphics and sound that the checksum of
the current card matches previous cards.

This works with both US and Japanese e-Readers, and either one can test cards for either other one. (So a
US e-Reader can be used to verify checksums on Japanese e-Reader cards!)

## I just wanna try it!

Check the [releases tab](https://github.com/igwgames/ereader-card-tester/releases) for a binary release.

This includes bmp files for jp and us, as well as a PDF image of a card you can print and use. (at 600dpi).

## Building

The code is available [on github](https://github.com/igwgames/ereader-card-tester).

This is built expecting to be set up in a project folder in
[the e-reader-dev repo](https://github.com/AkBKukU/e-reader-dev). If you're able to set up that repo and build
the sample project, this project should work too.

To build both Japanese and english dotcodes, simply run `make`. This will generate `card-tester-jp.bmp` and
`card-tester-us.bmp` in the same folder as this readme. .sav files will also be generated, though likely aren't
as useful.

### On a real e-Reader

<img alt="card on an e-reader" src="./gh-images/printedcard.jpg" width="600" />

There is a 600 dpi PDF of the card image in the `release` folder - print it on photo paper,
centered if using larger than 4x6 paper, then carefully cut on the marked cut lines.

You may also cut right up until the blue section of the card itself. If you feel so inclined, cut the corners
like a playing card, too.

You can now use this with both Japanese and US/Australian e-Readers.
