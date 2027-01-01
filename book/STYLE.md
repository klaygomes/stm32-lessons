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

- Never point ahead to a later chapter, and never use its examples. "Later on" is enough when the reader would otherwise wonder. `make check` fails on an `@sec-` that looks ahead. The exception: when a chapter has to name a part that gets its own lesson later, say in a few words what it does, and then say which chapter teaches it (chapter 18 does this for the ADC, the DAC, and the DMA). List the chapter in `ANNOUNCED_LATER` in `tools/check_coverage.py`.
- Don't say what a chapter doesn't have.
- Before writing, look at what the original has told the reader by that page, not at what we have already written.

## Keep the subject

`goals.yml` says what each chapter is about and what the reader can do afterwards, taken from the original guide. Each goal names the section that delivers it, and `make check` fails when that section is gone. A joke, a scene, or an exercise that serves none of the goals doesn't belong in the chapter.

## Let the reader do the work

Reading isn't learning. We want curiosity, surprise, and small successes on the way, like the best playful textbooks. We use their teaching ideas, never their text, section names, or look.

| Moment | When it helps | Write |
|---|---|---|
| Talk | Two parts that people mix up, or that need each other. Let them argue | `::: {.talk}`, every paragraph starts with `**Name:**` |
| Questions | What a beginner would really ask here, even if it feels silly | `::: {.questions}`, a definition list with two to four questions |
| Your move | The reader can work something out right now, on paper or on the board | `::: {.pencil}`, with the answer in a collapsed callout, "Check your answer" |
| Stop for a second | A question worth thinking about, without an answer. The next pages may help | `::: {.think}` |
| Code notes | Code where three or four lines carry the idea | `:::: {.code-notes}` around one code block and a numbered list, each item starting with a `piece of the line` |
| Recap | Once, right before the guesses: three to five things worth keeping | `::: {.recap}` |

- Every chapter has a recap and at least two other moments, in the middle, where the idea is hard. Three or four are usually enough. Vary them, so that no two neighboring chapters have the same shape.
- A moment replaces explanation, it doesn't repeat it. Turn a paragraph into a scene instead of adding a scene below it.
- Unlike the characters, moments are part of the story, and may carry a definition.
- A talk needs a real disagreement, and somebody learns something. Parts only say things that are technically true. Six to eight lines are plenty.
- Never put the answer to "Can you spot the bug?" right before it. A few sections earlier is fine.
- Surprise first, explanation second. Let the reader be wrong for a moment, without making fun of them.
- `chapters/38-rs485.qmd` shows all of them. That's a sample, not a template: most chapters need fewer.

Before an exercise or a joke goes in, ask:

- Can the reader solve it with what the course has said so far? If the answer needs a rule, the rule must be written down earlier, in plain words.
- Does the broken code really fail in the way the text says, in the program of this chapter? Follow it step by step.
- Does the recap give away the bug that comes right after it? Then say it differently.
- Is a number, a "nearly everybody", or a "half of all" really known? If not, leave it out.

## Titles

A title should sound like something you'd say, not like a menu entry. Vary them: a question, a promise, a small joke. Keep the word people will search for (USART, DMA, PWM).

| Robotic | Human |
|---|---|
| Make an LED breathe | Teaching an LED to breathe |
| Read a button | Is anyone pressing that button? |
| Move data without the CPU | DMA, or letting someone else carry the data |

## Give the reader something to hold

Never drop an idea and walk away. "A few extra parts next to the button" leaves the reader with nothing to look up.

- If an earlier chapter explains it, link to it with `@sec-`.
- If no chapter does, say its real name and link to an article that explains exactly that. The Portuguese edition links to an article in Portuguese when there's a good one, and says so when it's in English.
- Open every link before it goes in. Prefer pages that will still be there in five years: makers' documentation, Wikipedia, well-known sites, and estacouveflor.com.
- If it isn't worth a name and a link, leave it out.

## From the picture to the real name

**General rule, for every chapter: a metaphor introduces a new concept. Once the concept is explained, always use its real name.**

Go from broad to narrow, like a news story: a scene from everyday life, then the idea and its real name, then the details.

- A comparison opens the door, and then it has done its job. Once the real name is there, use it: "the interrupt arrives", not "the bell rings", all through the chapter, including titles, figures, and captions.
- This goes for pictures from earlier chapters, too. Once @sec-bit-band has explained bit-banding, say "bit-banding", not "the little door". Say "struct", not "form".
- A new idea may bring its own short scene. Go back to the real name right after it.
- Never let a comparison promise something else. "Now we'd like to hear something" in a chapter about interrupts made a reader wait for the buzzer.
- Before the program of a chapter, say in one sentence what it will do and what the reader will see.

## Say the name right away

When the text mentions a function, a macro, a struct, a register, a file, or a pin, its name comes in the same sentence: "`NVIC_SetPendingIRQ` triggers an interrupt from your program", not "there's a function that triggers an interrupt". Without the name, the reader has to stop and search the code for it. The sentence before a code block names what the block defines and says what it's for.

An interrupt goes by its name from ST's list, too: "the interrupt `EXTI0_IRQn`", not "interrupt 6". The number only appears where the text calculates with it or where it picks a bit, next to the name.

## Put the term next to what it names

Give a technical term in parentheses right where its meaning is explained, not in a sentence of its own afterwards. Then say what the reader does with it.

| Term comes late | Term in place |
|---|---|
| "A pin can change in two directions, from low to high or from high to low. You tell the EXTI which one. ST calls them the rising and the falling edge." | "A pin can change in two directions: from low to high (the *rising* edge) and from high to low (the *falling* edge). You tell the EXTI which of them you're interested in." |

A sentence of its own is right when the name is the surprise or the joke ("It's called bit-banding. Sounds like a punk band").

## Say what really happens, and answer the question

Describe a circuit or a chip by what you could measure: the voltage of the pin, in volts, and which way it goes. Not "the button brings ground", but "the button pulls the pin down to nearly 0 V". When the text asks a question, the next sentences answer it with the real term: "so that's the falling edge".

## The text stands without the drawing

An interactive drawing lets the reader try something, but many only read. Never start a passage with "Did you try the last two pins?" or "Did you play with the slider?" and build on the answer. Say what happens, show it (a table, a few lines of code, real numbers), and say why it was made that way. If ST doesn't give the reason, say so, and describe only the effect that can be counted or measured.

## New code gets a real explanation

The owner of this course found a chapter that showed six pieces of new code and hardly said what the lines do. Code that appears for the first time gets all of this:

- What each new line does, and what changes in the chip or in memory because of it. `{.code-notes}` is made for this. Keep each note to one or two short sentences; a longer story belongs in the text below. A line the reader has met before only needs its `@sec-`.
- Why that value, and why in that order. A number like `16 + 60` needs its origin right there, even when an earlier chapter or section has mentioned it: remind the reader in one sentence, and link.
- The reader knows basic C. Don't explain everyday syntax (`void`, `static`, a declaration, a `\` at the end of a line). Say why it's used here: "it takes no parameters, because the processor calls it".
- What kind of thing it is, when the language feature itself goes beyond basic C: a macro that writes declarations, `weak`, `alias`. Say what the compiler turns it into, and show the result.
- At least one real case, followed from beginning to end with real numbers or addresses.
- "It's ugly, but you only need it once" can come after the explanation, never in its place.

## Technical names

Write them normally. `terms.yml` gives every mention its color and its tip.

| Kind | Use it for | Looks like |
|---|---|---|
| `board` | Things you can point at on the Z500: LEDs, ports, jumpers | Green code |
| `chip` | Things inside the STM32: pins, timers, registers | Purple code |
| `idea` | Concepts: PWM, duty cycle | Dotted underline |

If a word means something else in one place, write `[remapping]{.plain}` there, and it gets no tip.

Write each tip as one or two friendly sentences. If a chip pin is wired to something on the board, say so. `make check` fails when a chapter uses a technical name in capitals that has no tip.

Every `chip` entry also has a `formal` line. The friendly tip says what the thing is for; the formal line, shown smaller below it, gives an engineer the exact version: the official name, the width, the address, the reset value, the bus, the allowed values. One line, at most 170 characters, taken from RM0008 or the datasheet and never from memory. It doesn't repeat the friendly tip, and it may use names the course hasn't explained. Write it with quotes: `formal: "GPIOB_ODR: 32 bits at 0x40010C0C, reset value 0x00000000."`

## Lose nothing by accident

1. Before writing, list every point of the original in `coverage/NN-name.md`, with its PDF page. Include figures, tips, warnings, and homework.
2. After writing, mark each point **kept** (where), **moved** (to which chapter, and why), or **dropped** (why). Use **pending** for something we still owe; `make check` prints it as a reminder.
3. A second reader, who did not write the chapter, compares the list with the original pages and adds anything missing.

`make check` fails when a written chapter has no list, or a row has no explanation.

## Pointing at ST's manual

Give the section number, never the page. The page is looked up in `manual.json`, and the link opens ST's own copy (RM0008, revision 21).

- For a term or a register, add `manual: "15.4.7"` in `terms.yml` or `registers.yml`. The tip and the bit explorer then link to the right page.
- When RM0008 has nothing on a term (the ARM parts, such as SysTick and the NVIC), give `url:` and `url_label:` of another official document, opened and checked.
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

- If a control sets a value that the program writes, show that line of code under the drawing, and let it change with the control.
- Every part that a diagram shows gets explained in the text: why it's there, what would happen without it, and why it has that value. Show the reader what goes wrong with a value that's too small or too big. If a part isn't worth a sentence, leave it out of the drawing. `chapters/15-buzzer.qmd` shows how.
- A unit or a rule that nobody has explained yet (ohms, amps, K, Ohm's law) is explained the first time it's needed.

- Live volts and milliamps are off until the reader switches them on: class `volts` or `amps` on the text (`rail` keeps a supply label visible), and the `values-toggle` form under the drawing. The choice holds for every circuit.
- Every wire ends on something. Check a screenshot for gaps and loose ends.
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
| Moment | The reader takes part: see "Let the reader do the work" | Sans serif, each kind with its own shape |
| Aside | A character says something beside the story | Colored bubble, sans serif, with a label |
| Warning | Something that can break the board, the computer, or worse | Solid yellow panel, bold label |
| Practice | Guess, spot the bug, your turn | One lilac panel at the end |
| Files | The chapter's starting and finished projects, added after the lead by itself | One white panel per download, like "Way on": a dark LED for the starting files, a lit one for the finished ones |
| Background | What we changed from the original | Small and gray, under a line |
| Way on | The chapters before and after, added by itself. The words are in `styles.css`, for both languages | Two white panels side by side, stacked on a phone |

- A warning is `::: {.danger}`. Use it only when something can really break, so that readers keep taking it seriously.
- Everything lines up to one column: same left edge, same right edge. The same level has the same font, size, and color on every page. `make check` measures this in a real browser, on desktop and phone width, and stops when something differs.
- Reuse the spacing that's there: blocks sit 2.5rem apart, and nothing gets a box inside a box. No indented paragraphs under list items.
- A number never leaves its unit (“72 MHz” stays on one line), and a table column takes the width its text needs. `filters/keep-together.lua` does both, so write plain text and plain tables.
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

## Chapter files

Every chapter with a program offers two downloads, added after the lead: the files you start with and the finished ones. Nothing is written in the chapter.

- Every zip carries the repository's `LICENSE`, which the license asks for.
- `projects.json` says, for each chapter, which example to copy, which files to bring from other chapters, and which example is the result. Keep it in step with the chapter's own "copy your project" sentence.
- `tools/make_downloads.py` zips the examples before each render, so the downloads never lag behind the code.
- `stm32f10x_conf.h` and the library are ST's and stay out of the zips. `tools/get-library.mk`, added to each zipped library project, fetches both from GitHub on the first `make`, pinned to one commit.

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
