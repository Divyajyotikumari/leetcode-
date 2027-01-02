#include <stdio.h>
#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
char** summaryRanges(int* nums, int numsSize, int* returnSize) {
    *returnSize = 0;
    if (numsSize <= 0) {
        return NULL;
    }

    char** result = (char**)malloc((size_t)numsSize * sizeof(char*));
    if (!result) {
        return NULL;
    }

    int i = 0;
    while (i < numsSize) {
        int start = nums[i];
        while (i + 1 < numsSize && nums[i + 1] == nums[i] + 1) {
            i++;
        }
        int end = nums[i];

        // Worst-case length: "-2147483648->-2147483648" + '\0' = 25 chars
        char* buf = (char*)malloc(32 * sizeof(char));
        if (!buf) {
            for (int k = 0; k < *returnSize; k++) {
                free(result[k]);
            }
            free(result);
            *returnSize = 0;
            return NULL;
        }

        if (start == end) {
            snprintf(buf, 32, "%d", start);
        } else {
            snprintf(buf, 32, "%d->%d", start, end);
        }

        result[*returnSize] = buf;
        (*returnSize)++;
        i++;
    }

    return result;
}
