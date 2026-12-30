#ifndef PINYIN_H
#define PINYIN_H

typedef struct {
    const char *digits;
    const char *sound;
    const char *characters;
} syllable;

extern const syllable syllables[];
extern const int syllable_count;

int Pinyin_Find(const char *digits, const syllable *found[], int most);

#endif
