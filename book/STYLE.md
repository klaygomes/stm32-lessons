# How we write

The original author sounds like a teacher sitting next to you. Keep that voice.

| The original does this | So we do this |
|---|---|
| Says "we" and "let's" | Work through the program together with the reader |
| Links to the last chapter | Open with what we did before and why this is next |
| "Actually, it's simple" | Take the fear out of a scary name, then explain it |
| "Some of you may ask..." | Ask the reader's question out loud, then answer it |
| "If it doesn't make sense, leave it for now" | Say when something can wait |
| "Friendly tip" | Give small hints, warmly |
| "Learn this one and you know them all" | Say what carries over to other parts |

## Write for someone reading in order

The reader has finished every earlier chapter and none of the later ones, whatever order we wrote them in.

- Never point ahead to a later chapter, and never use its examples. "Later on" is enough when the reader would otherwise wonder. `make check` fails on an `@sec-` that looks ahead.
- Don't say what a chapter doesn't have.
- Before writing, look at what the original has told the reader by that page, not at what we have already written.

## Titles

A title should sound like something you'd say, not like a menu entry. Vary them: a question, a promise, a small joke. Keep the word people will search for (USART, DMA, PWM).

| Robotic | Human |
|---|---|
| Make an LED breathe | Teaching an LED to breathe |
| Read a button | Is anyone pressing that button? |
| Move data without the CPU | DMA, or letting someone else carry the data |

## Technical names

Write them normally. `terms.yml` gives every mention its color and its tip.

| Kind | Use it for | Looks like |
|---|---|---|
| `board` | Things you can point at on the Z500: LEDs, ports, jumpers | Green code |
| `chip` | Things inside the STM32: pins, timers, registers | Purple code |
| `idea` | Concepts: PWM, duty cycle | Dotted underline |

If a word means something else in one place, write `[remapping]{.plain}` there, and it gets no tip.

Write each tip as one or two friendly sentences. If a chip pin is wired to something on the board, say so. `make check` fails when a chapter uses a technical name in capitals that has no tip.

## Lose nothing by accident

1. Before writing, list every point of the original in `coverage/NN-name.md`, with its PDF page. Include figures, tips, warnings, and homework.
2. After writing, mark each point **kept** (where), **moved** (to which chapter, and why), or **dropped** (why). Use **pending** for something we still owe; `make check` prints it as a reminder.
3. A second reader, who did not write the chapter, compares the list with the original pages and adds anything missing.

`make check` fails when a written chapter has no list, or a row has no explanation.

## Pointing at ST's manual

Give the section number, never the page. The page is looked up in `manual.json`, and the link opens ST's own copy (RM0008, revision 21).

- For a term or a register, add `manual: "15.4.7"` in `terms.yml` or `registers.yml`. The tip and the bit explorer then link to the right page.
- In the text, write `[these tables]{manual="9.3.7"}`.
- After replacing the PDF, run `python3 tools/find_manual_pages.py`. The build stops if a section no longer exists.

RM0008 covers several chips. For ours, use chapter 7 for RCC (chapter 8 is for the F105 and F107).

## Bit operations

Nobody should have to work out `(0x6u << 12) | (1u << 11)` in their head. The bit explorer finds bit operations by itself, in code blocks and in inline code, and shows them step by step.

- Write the code normally. There is nothing to mark.
- For code that changes inside a diagram, wrap the statement in `<span class="bits-live">`. The explorer reads what it shows at that moment.
- Add each new register to `registers.yml`, with the fields we use and what their values mean. That is where the last step gets its explanation. `make check` fails when one is missing.
- A constant that is not on the page goes under `constants` in the same file.
- In the text, explain what the bits do. Do not walk through the binary.

## Interactive diagrams

- Everything in a diagram follows the controls. Nothing moves on its own clock.
- Put the controls in a `<form onsubmit="return false">`, so two copies on one page never share radio buttons.
- Pointing at a chapter link shows its title and lead paragraph, so the lead has to make sense on its own.
- Pointing at a figure link shows a preview, which is a second copy of the diagram. The reader likes this, so keep it, and make sure two copies never affect each other.
- Never use an `id` inside a diagram. Use `data-` attributes and look them up inside the element.

## The board map

Every part a reader could wonder about has a spot in `diagrams/_board-map.qmd`, not only the 33 parts the original numbers. Identify a part from its schematic, never from its looks. When a chapter mentions a part that has no spot, add one.

## Levels of text

A reader should see what a piece of text is for before reading it. Each level has one look, and `styles.css` gives it automatically.

| Level | What it is for | Look |
|---|---|---|
| Lead | The first paragraph: why this chapter matters | Slightly larger serif, same color |
| Story | The explanation itself | Normal serif |
| Figure | Something to look at or play with | White panel with a small caption |
| Command or code | Something to type or read as code | Dark panel |
| Output | What the computer answers: a `text` block | Light panel with a line around it |
| Aside | A character says something beside the story | Colored bubble, sans serif, with a label |
| Warning | Something that can break the board, the computer, or worse | Solid yellow panel, bold label |
| Practice | Guess, spot the bug, your turn | One lilac panel at the end |
| Background | What we changed from the original | Small and gray, under a line |

- A warning is `::: {.danger}`. Use it only when something can really break, so that readers keep taking it seriously.
- Everything lines up to one column: same left edge, same right edge. The same level has the same font, size, and color on every page. `make check` measures this in a real browser, on desktop and phone width, and stops when something differs.
- Never set a width or a color inside a chapter. If a new kind of text is needed, add it as a level to this table and to `styles.css`.
- The story must make sense when somebody skips every aside. Never put a step or a definition in one.
- Keep the headings "Before you go on, take a guess" (or "Before you run it, take a guess"), "Can you spot the bug?", "Your turn", and "What we changed from the original" exactly like this. The look depends on them.
- To show parts on the board, use `:::: {.board-photo show="25 26 38"}`. It numbers them, lists the names, and draws one outline around parts that are close together.

## The cast

They come from estacouveflor.com. Use each one at most once per chapter, only when there is something to say.

| Avatar | Says | Write |
|---|---|---|
| Romanesco with the chip | A reminder about the hardware | `::: {.mascot .romanesco}` |
| Broccoli with the wrench | What to check when it does not work | `::: {.mascot .broccoli}` |
| Sleepy cauliflower | This part can wait | `::: {.mascot .cauliflower}` |

The look follows estacouveflor.com: its colors, fonts, and artwork are in `styles.css`.

## What robotic text looks like

The owner of this course found these in finished chapters. The facts were right, and it still sounded like a machine.

| Robotic | Why | Human |
|---|---|---|
| "We'll do it on a real board, the Z500 by PRECHIN. The chip in the middle of it is an STM32F103ZET6. You can follow along with a different board, but then the pins will be different." | Fact, fact, condition. Nobody is there | "Do you have a different board? You can still follow along. But you'll spend half your evening translating." |
| "This course is about the Z500. It's written for people who are new to this." | Describes itself like a brochure | "So you've got this blue board with far too many parts on it." |
| "That one cable does three jobs: it powers the board, loads your programs, and carries messages." | A tidy list where a person would react | "Did a small light come on? Then your board is alive!" |

After writing a chapter, read only its paragraphs, from top to bottom, and ask of each one: does somebody say this to somebody? Is there a reason to care, a reaction, a small picture, or a question? Three plain statements in a row are the warning sign. Tables, steps, and lists of facts may stay dry.

## Say what we could not test

Every program is tried on the Z500 before its chapter goes online. Some chapters need a part that isn't on the board (a screen, a card, a sensor, a second board). Then:

- Test everything that works without the part, and compare the rest with the datasheet.
- Say so in the chapter, right where the reader runs the program:

```markdown
::: {.callout-note}
## We couldn't try all of this
We don't have the screen here, so this program builds, but nobody has seen it run yet. If you try it, tell us how it went.
:::
```

- Never write "we measured" or "we tried" about such a part.

## Keep the pace

The approved chapters are the measure. Their sentences have 11 to 13 words on average, and a third to half of them talk to the reader. They have at most two tables. When a third one appears, turn it into a conversation or into something to click.

## Returning readers

Browsers keep style and script files for hours. `tools/stamp_files.py` adds a fingerprint of the content to each address after rendering, so a changed file is always fetched. `make check` stops when one is missing, and when a drawing comes out in plain black.

## Check before publishing

- Read it aloud. If you wouldn't say it to a friend, rewrite it.
- Mix long and short sentences. A row of short ones sounds like a robot.
- Explain why before how. Let one idea lead into the next.
- Use contractions. Use lists only for real lists, not for explanations.
- Open with the reader: a scene they know or a question they have. Never open by describing the course or the chapter ("This course is about...", "It's written for...").
- Watch for lists in disguise: "We go slowly, we explain why, and there's always something to try" is a brochure, not a person.
- Never invent a story. "We tried it" must be true.
- Keep every useful point from the original, or say what was left out.
- No em dashes.
- Do not re-explain ideas from earlier chapters. Point to them with `@sec-name`.
- Never type a chapter or figure number for our own content. Use `@sec-name` and `@fig-name`.

`chapters/20-pwm.qmd` is the example to follow.
