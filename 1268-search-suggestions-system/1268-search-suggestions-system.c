#include <stdlib.h>
#include <string.h>

static int cmpStr(const void* a, const void* b) {
    const char* s1 = *(const char* const*)a;
    const char* s2 = *(const char* const*)b;
    return strcmp(s1, s2);
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
char*** suggestedProducts(char** products, int productsSize, char* searchWord,
                          int* returnSize, int** returnColumnSizes) {
    int n = (int)strlen(searchWord);
    *returnSize = n;

    char*** result = (char***)malloc((size_t)n * sizeof(char**));
    int* colSizes = (int*)malloc((size_t)n * sizeof(int));
    *returnColumnSizes = colSizes;

    if (!result || !colSizes) {
        free(result);
        free(colSizes);
        *returnSize = 0;
        return NULL;
    }

    qsort(products, (size_t)productsSize, sizeof(char*), cmpStr);

    int start = 0;
    for (int i = 0; i < n; i++) {
        int prefixLen = i + 1;

        // Binary search for the first product >= current prefix of searchWord
        int left = start;
        int right = productsSize;
        while (left < right) {
            int mid = left + (right - left) / 2;
            if (strncmp(products[mid], searchWord, (size_t)prefixLen) < 0) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }
        start = left;

        int count = 0;
        char** suggestions = (char**)malloc(3 * sizeof(char*));
        for (int j = start; j < productsSize && count < 3; j++) {
            if (strncmp(products[j], searchWord, (size_t)prefixLen) == 0) {
                suggestions[count++] = products[j];
            } else {
                break;
            }
        }

        result[i] = suggestions;
        colSizes[i] = count;
    }

    return result;
}
