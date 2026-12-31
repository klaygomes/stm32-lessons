# STM32, step by step

A friendly course for programming a real microcontroller, for people who have never done it before. It uses the PRECHIN Z500 board (STM32F103ZET6), and you try every program on the board yourself.

**Take the course: [www.estacouveflor.com/stm32-lessons](https://www.estacouveflor.com/stm32-lessons/)**

**Em português do Brasil: [www.estacouveflor.com/stm32-lessons/pt](https://www.estacouveflor.com/stm32-lessons/pt/)**

It's an English adaptation of the Chinese guide *普中 STM32F1xx 开发攻略* (V2.0) by PRECHIN. All 57 chapters are there. Some programs need a part that we didn't have (a screen, a card, a network cable), and then the chapter says what we could try and what we couldn't.

## What makes it different

- **You can play with the diagrams.** Pick a pin mode, move a slider, or watch the bits of a register move.
- **No hidden steps.** You write every file yourself, with free command-line tools on Mac, Linux, or Windows.
- **Checked against the original.** `book/coverage/` says where every point of the original went, and [errata.md](errata.md) lists the mistakes we found in it.

## What's in here

| Folder | What it holds |
|---|---|
| `book/chapters` | The text of the course |
| `book/diagrams` | The interactive diagrams |
| `book/coverage` | Every point of the original: kept, moved, or dropped |
| `book/goals.yml` | What each chapter is about, and the section that delivers each goal |
| `book-pt` | The Brazilian Portuguese edition. Its diagrams are built from the English ones |
| `examples` | The programs, one folder for each chapter |

## Build the book

You need [Quarto](https://quarto.org) 1.11.10, Python 3, Node.js 24, and Chrome.

```bash
cd book
make check
make preview
```

For the Portuguese edition, do the same in `book-pt`.

`make check` runs every check and builds the pages. `make preview` shows them at `http://localhost:4322`.

## Build an example

You need `arm-none-eabi-gcc` and `make`.

```bash
cd examples/08-first-led
make
```

The examples from chapter 10 on also need ST's library, which isn't ours to share. Download [STSW-STM32054](https://www.st.com/en/embedded-software/stsw-stm32054.html), put it in `examples/library`, and copy its `stm32f10x_conf.h` into the example. Chapters 9 and 10 show you how.

## Credits

Our own text, diagrams, and programs are under the [MIT + No Capture License](LICENSE) (MITNC-1.1, source-available). What comes from the PRECHIN guide stays under Creative Commons Attribution. FatFs, TJpgDec, lwIP, the Unihan table, the fonts, and the vegetable characters are not part of either: the [credits](https://www.estacouveflor.com/stm32-lessons/credits.html) say whose they are.

The original guide is by [PRECHIN (普中)](http://www.prechin.cn). The author gave permission by email, under a Creative Commons Attribution license. This is not an official PRECHIN product. See the [credits](https://www.estacouveflor.com/stm32-lessons/credits.html) for what changed.
