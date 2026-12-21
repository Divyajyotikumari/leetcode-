#include <stdlib.h>

static int cmpInt(const void* a, const void* b) {
    int x = *(const int*)a;
    int y = *(const int*)b;
    return (x > y) - (x < y);
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* successfulPairs(int* spells, int spellsSize, int* potions, int potionsSize,
                     long long success, int* returnSize) {
    int* result = (int*)malloc((size_t)spellsSize * sizeof(int));
    *returnSize = spellsSize;
    if (!result) {
        return NULL;
    }

    qsort(potions, (size_t)potionsSize, sizeof(int), cmpInt);

    for (int i = 0; i < spellsSize; i++) {
        long long spell = spells[i];
        // Minimum potion strength needed: ceil(success / spell)
        long long minPotion = (success + spell - 1) / spell;

        int left = 0;
        int right = potionsSize - 1;
        int firstValid = potionsSize;

        while (left <= right) {
            int mid = left + (right - left) / 2;
            if ((long long)potions[mid] >= minPotion) {
                firstValid = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }

        result[i] = potionsSize - firstValid;
    }

    return result;
}
