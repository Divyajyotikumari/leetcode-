#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 20003 // Prime number for low collision rate

typedef struct Entry {
    char* word;
    int targetCount;
    int currentCount;
    struct Entry* next;
} Entry;

unsigned int hashFunc(const char* str, int len) {
    unsigned int h = 2166136261u;
    for (int i = 0; i < len; i++) {
        h ^= (unsigned char)str[i];
        h *= 16777619u;
    }
    return h % HASH_SIZE;
}

Entry* findEntry(Entry** table, const char* str, int len) {
    unsigned int h = hashFunc(str, len);
    Entry* curr = table[h];
    while (curr != NULL) {
        if (strncmp(curr->word, str, len) == 0 && curr->word[len] == '\0') {
            return curr;
        }
        curr = curr->next;
    }
    return NULL;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* findSubstring(char* s, char** words, int wordsSize, int* returnSize) {
    *returnSize = 0;
    if (!s || !words || wordsSize == 0) {
        return NULL;
    }

    int sLen = strlen(s);
    int wordLen = strlen(words[0]);
    int totalLen = wordsSize * wordLen;

    if (sLen < totalLen) {
        return NULL;
    }

    Entry** table = (Entry**)calloc(HASH_SIZE, sizeof(Entry*));
    Entry** allEntries = (Entry**)malloc(wordsSize * sizeof(Entry*));
    int uniqueWords = 0;

    // Build target frequency map
    for (int i = 0; i < wordsSize; i++) {
        Entry* e = findEntry(table, words[i], wordLen);
        if (e != NULL) {
            e->targetCount++;
        } else {
            unsigned int h = hashFunc(words[i], wordLen);
            e = (Entry*)malloc(sizeof(Entry));
            e->word = words[i];
            e->targetCount = 1;
            e->currentCount = 0;
            e->next = table[h];
            table[h] = e;
            allEntries[uniqueWords++] = e;
        }
    }

    int* result = (int*)malloc((sLen - totalLen + 1) * sizeof(int));

    // Slide a window of word-sized chunks for each possible offset [0 .. wordLen - 1]
    for (int offset = 0; offset < wordLen; offset++) {
        int left = offset;
        int matchedWords = 0;

        // Reset current window counts
        for (int i = 0; i < uniqueWords; i++) {
            allEntries[i]->currentCount = 0;
        }

        for (int right = offset; right + wordLen <= sLen; right += wordLen) {
            Entry* e = findEntry(table, s + right, wordLen);

            if (e != NULL) {
                e->currentCount++;
                matchedWords++;

                // Shrink window from left if a word appears too many times
                while (e->currentCount > e->targetCount) {
                    Entry* leftEntry = findEntry(table, s + left, wordLen);
                    leftEntry->currentCount--;
                    matchedWords--;
                    left += wordLen;
                }

                // All words matched in exact quantity
                if (matchedWords == wordsSize) {
                    result[(*returnSize)++] = left;
                    Entry* leftEntry = findEntry(table, s + left, wordLen);
                    leftEntry->currentCount--;
                    matchedWords--;
                    left += wordLen;
                }
            } else {
                // Reset window when encountering an invalid word
                for (int i = 0; i < uniqueWords; i++) {
                    allEntries[i]->currentCount = 0;
                }
                matchedWords = 0;
                left = right + wordLen;
            }
        }
    }

    // Free hash map memory
    for (int i = 0; i < uniqueWords; i++) {
        free(allEntries[i]);
    }
    free(allEntries);
    free(table);

    return result;
}
