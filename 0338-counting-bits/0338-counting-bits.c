#include <stdlib.h>

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* countBits(int n, int* returnSize) {
    *returnSize = n + 1;
    int* ans = (int*)malloc((size_t)(n + 1) * sizeof(int));
    if (!ans) {
        *returnSize = 0;
        return NULL;
    }

    ans[0] = 0;
    for (int i = 1; i <= n; i++) {
        // i >> 1 drops the last bit (already computed), (i & 1) checks if the last bit is 1
        ans[i] = ans[i >> 1] + (i & 1);
    }

    return ans;
}
