#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    int val;
    int idx;
} Pair;

static int cmp_pair(const void* a, const void* b) {
    const Pair* p = (const Pair*)a;
    const Pair* q = (const Pair*)b;
    if (p->val != q->val) {
        return (p->val < q->val) ? -1 : 1;
    }
    return (p->idx < q->idx) ? -1 : (p->idx > q->idx);
}

bool containsNearbyDuplicate(int* nums, int numsSize, int k) {
    if (numsSize <= 1 || k <= 0) {
        return false;
    }

    Pair* pairs = (Pair*)malloc((size_t)numsSize * sizeof(Pair));
    if (!pairs) {
        return false;
    }

    for (int i = 0; i < numsSize; i++) {
        pairs[i].val = nums[i];
        pairs[i].idx = i;
    }

    qsort(pairs, (size_t)numsSize, sizeof(Pair), cmp_pair);

    for (int i = 1; i < numsSize; i++) {
        if (pairs[i].val == pairs[i - 1].val) {
            if (pairs[i].idx - pairs[i - 1].idx <= k) {
                free(pairs);
                return true;
            }
        }
    }

    free(pairs);
    return false;
}
