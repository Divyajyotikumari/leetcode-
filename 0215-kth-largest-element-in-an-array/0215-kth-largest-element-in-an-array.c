#include <stdlib.h>

int findKthLargest(int* nums, int numsSize, int k) {
    const int OFFSET = 10000;
    const int RANGE = 20001; // covers -10000 to 10000 inclusive

    int* count = (int*)calloc((size_t)RANGE, sizeof(int));
    if (!count) {
        return 0;
    }

    // Count occurrences of each value shifted by OFFSET
    for (int i = 0; i < numsSize; i++) {
        count[nums[i] + OFFSET]++;
    }

    // Traverse from largest value down to smallest
    int remaining = k;
    for (int i = RANGE - 1; i >= 0; i--) {
        remaining -= count[i];
        if (remaining <= 0) {
            free(count);
            return i - OFFSET;
        }
    }

    free(count);
    return 0;
}
