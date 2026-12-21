#include <stdlib.h>
#include <stdbool.h>

#define MAX_VAL 1001

typedef struct {
    int current;
    bool inHeap[MAX_VAL];
} SmallestInfiniteSet;

SmallestInfiniteSet* smallestInfiniteSetCreate() {
    SmallestInfiniteSet* obj = (SmallestInfiniteSet*)malloc(sizeof(SmallestInfiniteSet));
    if (!obj) {
        return NULL;
    }
    obj->current = 1;
    for (int i = 0; i < MAX_VAL; i++) {
        obj->inHeap[i] = false;
    }
    return obj;
}

int smallestInfiniteSetPopSmallest(SmallestInfiniteSet* obj) {
    // Find the smallest number currently available
    while (obj->current < MAX_VAL && obj->inHeap[obj->current]) {
        // Not needed when tracking removed, so instead check added-back below:
        break;
    }
    int ans = obj->current;
    obj->inHeap[ans] = true; // mark as popped (removed)
    while (obj->current < MAX_VAL && obj->inHeap[obj->current]) {
        obj->current++;
    }
    return ans;
}

void smallestInfiniteSetAddBack(SmallestInfiniteSet* obj, int num) {
    if (num < MAX_VAL && obj->inHeap[num]) {
        obj->inHeap[num] = false; // mark as present again
        if (num < obj->current) {
            obj->current = num;
        }
    }
}

void smallestInfiniteSetFree(SmallestInfiniteSet* obj) {
    free(obj);
}
