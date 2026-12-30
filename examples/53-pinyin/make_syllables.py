"""Makes syllables.c from Unihan_Readings.txt (https://www.unicode.org/Public/UCD/latest/ucd/Unihan.zip)."""
import re
import sys
import unicodedata

KEYS = {letter: key for key, letters in zip("23456789", "abc def ghi jkl mno pqrs tuv wxyz".split()) for letter in letters}


def without_tone(reading):
    letters = unicodedata.normalize("NFD", reading).replace("u\u0308", "v")
    return "".join(letter for letter in letters if letter.isascii())


def is_simplified(character):
    try:
        character.encode("gb2312")
        return True
    except UnicodeEncodeError:
        return False


found = {}
for line in open(sys.argv[1], encoding="utf-8"):
    if "\tkHanyuPinlu\t" not in line:
        continue
    number, _, readings = line.rstrip("\n").split("\t")
    character = chr(int(number[2:], 16))
    if not is_simplified(character):
        continue
    for reading, count in re.findall(r"(\S+?)\((\d+)\)", readings):
        syllable = without_tone(reading)
        if re.search("[aeiouv]", syllable):
            characters = found.setdefault(syllable, {})
            characters[character] = characters.get(character, 0) + int(count)

print("/* Made by make_syllables.py from the Unihan database. See UNICODE-LICENSE.txt. */")
print('#include "pinyin.h"\n\nconst syllable syllables[] = {')
rows = [("".join(KEYS[letter] for letter in syllable), syllable, characters) for syllable, characters in found.items()]
for digits, syllable, characters in sorted(rows, key=lambda row: (len(row[0]), row[0], -sum(row[2].values()))):
    print(f'    {{"{digits}", "{syllable}", "{"".join(sorted(characters, key=lambda c: -characters[c]))}"}},')
print("};\n\nconst int syllable_count = sizeof(syllables) / sizeof(syllables[0]);")
