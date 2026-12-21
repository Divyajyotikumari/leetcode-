#include <stdlib.h>
#include <string.h>

static void backtrack(int start, int k, int remaining, int* current, int depth,
                      int** result, int* colSizes, int* count) {
    if (depth == k) {
        if (remaining == 0) {
            result[*count] = (int*)malloc((size_t)k * sizeof(int));
            memcpy(result[*count], current, (size_t)k * sizeof(int));
            colSizes[*count] = k;
            (*count)++;
        }
        return;
    }

    for (int num = start; num <= 9; num++) {
        // Prune: since num only increases, if num > remaining no valid sum is possible
        if (num > remaining) {
            break;
        }
        current[depth] = num;
        backtrack(num + 1, k, remaining - num, current, depth + 1,
                  result, colSizes, count);
    }
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
int** combinationSum3(int k, int n, int* returnSize, int** returnColumnSizes) {
    // Maximum combinations from {1..9} for any fixed k is C(9, 4) = 126
    const int MAX_COMBS = 126;

    int** result = (int**)malloc((size_t)MAX_COMBS * sizeof(int*));
    int* colSizes = (int*)malloc((size_t)MAX_COMBS * sizeof(int));
    int* current = (int*)malloc((size_t)k * sizeof(int));

    if (!result || !colSizes || !current) {
        free(result);
        free(colSizes);
        free(current);
        *returnSize = 0;
        *returnColumnSizes = NULL;
        return NULL;
    }

    int count = 0;
    backtrack(1, k, n, current, 0, result, colSizes, &count);

    free(current);
    *returnSize = count;
    *returnColumnSizes = colSizes;
    return result;
}
