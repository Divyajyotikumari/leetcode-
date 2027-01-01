#include <stdbool.h>
#include <string.h>

bool wordPattern(char* pattern, char* s) {
    const char* mapWord[26] = {NULL};
    int mapLen[26] = {0};

    char* ptr = s;

    for (int i = 0; pattern[i] != '\0'; i++) {
        // Skip any leading spaces
        while (*ptr == ' ') {
            ptr++;
        }

        // If s ran out of words before pattern ended
        if (*ptr == '\0') {
            return false;
        }

        // Extract the current word as [wordStart, wordStart + wordLen)
        const char* wordStart = ptr;
        while (*ptr != ' ' && *ptr != '\0') {
            ptr++;
        }
        int wordLen = (int)(ptr - wordStart);

        int idx = pattern[i] - 'a';

        if (mapWord[idx] != NULL) {
            // Letter already mapped: ensure it maps to the exact same word
            if (mapLen[idx] != wordLen || strncmp(mapWord[idx], wordStart, wordLen) != 0) {
                return false;
            }
        } else {
            // Letter not mapped yet: ensure no other letter maps to this word
            for (int j = 0; j < 26; j++) {
                if (mapWord[j] != NULL &&
                    mapLen[j] == wordLen &&
                    strncmp(mapWord[j], wordStart, wordLen) == 0) {
                    return false;
                }
            }
            mapWord[idx] = wordStart;
            mapLen[idx] = wordLen;
        }
    }

    // Ensure no extra words remain in s
    while (*ptr == ' ') {
        ptr++;
    }
    return *ptr == '\0';
}
