# Coverage: chapter 53

Every point in the original, and where it went.

| PDF page | Point in the original | Status | Where, or why |
|---|---|---|---|
| 800 | Chapter 53 "Pinyin input method experiment": the touch screen as an input device, used for a simple T9 Chinese pinyin input | kept | The introduction and Put it together |
| 800 | What the program does: check the fonts, then run the input method | kept | The introduction and Put it together |
| 800 | Keys: KEY_UP and KEY1 page through matches, KEY2 calibrates the touch screen, KEY0 clears input and results; DS0 blinks | kept | Put it together |
| 800 | Chapter map 53.1 to 53.4: pinyin input, hardware, software, result | dropped | Our page has its own contents list |
| 801 | Computers have many Chinese input methods (pinyin, Wubi, stroke, area-position code); pinyin is the most used, with full and double pinyin variants | kept | Write what you hear, pinyin; the other methods are left out |
| 801 | T9 is the most used on phones: developed by Tegic Communications (USA), over 9000 characters, more than ten languages, a world standard for small devices | kept | Write what you hear |
| 801 | Figure: phone keypad 1 to 9 (2 abc, 3 def, 4 ghi, 5 jkl, 6 mno, 7 pqrs, 8 tuv, 9 wxyz) | kept | The diagram |
| 801 | Multi-tap example: typing the two characters for "China" (zhong, guo) takes 12 plus 6 = 18 presses | kept | Write what you hear, and the diagram counts both ways |
| 801 | T9: zhong is 9 4 6 6 4; word association then offers the next character, so 5 presses in all | kept | Write what you hear, and the diagram counts both ways |
| 801 | This version does input only, with no word association | kept | The sleepy cauliflower |
| 801 | The method rests on an index table from digit strings to pinyin | kept | The big table |
| 802 | Code: the code tables: one string of characters per syllable (PY_mb_space, a, ai, an ... zu, zuan, zui, zun, zuo) | kept | The big table, in one table |
| 802 | Code: the index table py_index3: digit string, pinyin, pointer to the characters, from the empty entry up to 6-digit syllables (chuang, shuang, zhuang) | kept | The big table, in one table |
| 802 | Code: py_index struct: py_input (digits), py (pinyin), pymb (characters) | kept | The big table, in one table |
| 802 | One digit string can stand for several syllables, so several tables | kept | Write what you hear and The big table |
| 803 | Lookup: compare the typed digits with every entry, keep all exact matches, let the user choose the syllable and then the character | kept | Find it and Put it together, with the character as well |
| 803 | No exact match: return the longest partial match (typing 323 gives the results for 32), which also warns of a typing error | kept | Put it together, press; keys that fit nothing are not taken |
| 803 | Four steps: type digits; search the table; show the matching pinyin and characters; the user picks | kept | The diagram and Put it together |
| 803-804 | Hardware used: DS0, KEY_UP, KEY2, KEY1, KEY0, serial port 1, TFTLCD, external flash; role of each | kept | Put it together |
| 804 | Restated goals; project 45 adds group T9INPUT with pinyin_input.c, pinyin_input.h and pinyin_mb.h | dropped | We show every new file |
| 804 | Code: global t9 object: the lookup function and an empty match list | dropped | Our search needs neither of them |
| 804-805 | Code: str_match: 0xFF for an exact match, otherwise the number of leading characters that agree | dropped | Our search needs neither of them |
| 805-806 | Code: get_matched_pymb: scan the whole table, collect exact matches, remember the best partial one | kept | Find it, shorter |
| 805-806 | Return value: bit 7 marks a partial match; bits 6:0 give the number of exact matches or the matched length | kept | Find it, shorter |
| 806 | Code: get_pymb: wrapper that fills t9's list | dropped | A function that only calls another one |
| 806 | Code: PY_Test: print partial, exact or no matches over serial | kept | Put it together, show |
| 806 | Explanation: four functions, get_matched_pymb is the core | kept | Find it |
| 807 | Code: pinyin_input.h: py_index, MAX_MATCH_PYMB 10, pyinput struct (function pointer and match list), prototypes | kept | The big table |
| 807 | pinyin_mb.h holds all the tables, every character that can be typed; too big to print | kept | The big table, with a link to the whole file |
| 807-808 | Code: main.c includes; key label tables (a delete arrow with DEL, 2 to 9 with their letters); key width and height variables | kept | Nine keys on the glass |
| 808 | Code: PY_Input_UI: draw the 3x3 grid and both labels in each key | kept | Nine keys on the glass |
| 808-809 | Code: PY_Input_Key_staset: paint a key green when pressed, white when released, and redraw its labels | kept | Nine keys on the glass |
| 809-810 | Code: PY_Input_Keynum: scan the touch panel, find the key 1 to 9, report each press once, restore the colour on release | kept | Nine keys on the glass, and the finger in Put it together |
| 810 | Code: py_show_result: show the current index, its pinyin and characters, and print both over serial | kept | Put it together, show |
| 810-811 | Code: main setup: LED, USART1, LCD, keys, flash, TP_Init, memory pool, FatFs, mounts | kept | Put it together |
| 811 | Code: RESTART label: wait for fonts, print titles, key help and the labels Input, Matches, Pinyin, Current, Result | kept | Put it together, shorter |
| 811 | Code: key size by LCD controller macro: 60x40, 86x43 or 140x70; keyboard drawn at (30, 195) | dropped | Our screen has one size |
| 811-812 | Code: main loop: every 10 ms read the keypad; key 1 deletes, others append a digit (7-byte buffer, 6 digits and the terminator) | kept | Put it together, press |
| 812 | Code: look up; exact gives the count; partial truncates the input to the matched length and looks up again; no match removes the last digit | kept | Put it together, press (see errata.md) |
| 812-813 | Code: show the match count, the valid digits and the first result | kept | Put it together, show |
| 813 | Code: KEY2 calibrates (resistive panels only) and restarts | kept | Put it together |
| 813 | Code: with matches: KEY_UP next, KEY1 previous (both wrap), KEY0 clear and restart | kept | Put it together |
| 813 | Code: toggle LED1 every 30 loops | kept | Put it together, DS0 changes with every key |
| 813-814 | Explanation of the four UI functions | kept | Nine keys on the glass |
| 814 | Character selection is not implemented; left to the reader as an easy extension | kept | Put it together, pick: ours can do it |
| 814 | Note: kbdxsize and kbdysize are set automatically by LCD resolution | dropped | Our screen has one size |
| 814 | Result figure: titles, empty fields and the on-screen keypad | kept | The picture at the end of Put it together |
| 814 | Result figure: input 52, 2 matches, pinyin ka, current 1, the characters | kept | The picture at the end of Put it together |
| 814-815 | DEL backspaces; with several matches KEY_UP and KEY1 choose the pinyin; KEY0 clears; KEY2 calibrates | kept | Put it together |
| 815 | Homework heading is present but no task is given | dropped | Nothing to keep; we wrote our own tasks |
