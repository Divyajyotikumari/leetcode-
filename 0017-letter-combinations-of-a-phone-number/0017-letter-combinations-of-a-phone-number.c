#include <stdlib.h>
#include <string.h>

static const char* KEYPAD[10] = {
    "",     // 0
    "",     // 1
    "abc",  // 2
    "def",  // 3
    "ghi",  // 4
    "jkl",  // 5
    "mno",  // 6
    "pqrs", // 7
    "tuv",  // 8
    "wxyz"  // 9
};

static void backtrack(const char* digits, int idx, int len,
                      char* current, char** result, int* count) {
    if (idx == len) {
        current[len] = '\0';
        result[*count] = (char*)malloc((size_t)(len + 1) * sizeof(char));
        strcpy(result[*count], current);
        (*count)++;
        return;
    }

    const char* letters = KEYPAD[digits[idx] - '0'];
    for (int i = 0; letters[i] != '\0'; i++) {
        current[idx] = letters[i];
        backtrack(digits, idx + 1, len, current, result, count);
    }
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** letterCombinations(char* digits, int* returnSize) {
    int len = (int)strlen(digits);
    if (len == 0) {
        *returnSize = 0;
        return NULL;
    }

    int total = 1;
    for (int i = 0; i < len; i++) {
        total *= (int)strlen(KEYPAD[digits[i] - '0']);
    }

    char** result = (char**)malloc((size_t)total * sizeof(char*));
    char* current = (char*)malloc((size_t)(len + 1) * sizeof(char));
    if (!result || !current) {
        free(result);
        free(current);
        *returnSize = 0;
        return NULL;
    }

    int count = 0;
    backtrack(digits, 0, len, current, result, &count);

    free(current);
    *returnSize = count;
    return result;
}
