#include <string.h>

#include "pinyin.h"

// start snippet find
int Pinyin_Find(const char *digits, const syllable *found[], int most)
{
    size_t length = strlen(digits);
    int count = 0;

    for (int i = 0; length > 0 && i < syllable_count && count < most; i++) {
        if (strncmp(syllables[i].digits, digits, length) == 0) {
            found[count++] = &syllables[i];
        }
    }
    return count;
}
// end snippet find
