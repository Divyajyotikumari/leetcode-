#include <stdlib.h>

#define HASH_SIZE 20011 // Prime number for low collisions

typedef struct Node {
    int val;
    int index;
    struct Node* next;
} Node;

unsigned int hashInt(int val) {
    // Handle negative numbers safely before taking modulo
    unsigned int u = (unsigned int)val;
    return u % HASH_SIZE;
}

/**
 * Note: The returned array must be malloced, assume caller calls free().
 */
int* twoSum(int* nums, int numsSize, int target, int* returnSize) {
    Node** table = (Node**)calloc(HASH_SIZE, sizeof(Node*));
    int* result = (int*)malloc(2 * sizeof(int));
    *returnSize = 2;

    for (int i = 0; i < numsSize; i++) {
        int complement = target - nums[i];
        unsigned int h = hashInt(complement);

        // Search for complement in hash table
        Node* curr = table[h];
        while (curr != NULL) {
            if (curr->val == complement) {
                result[0] = curr->index;
                result[1] = i;

                // Free allocated hash table memory
                for (int j = 0; j < HASH_SIZE; j++) {
                    Node* n = table[j];
                    while (n != NULL) {
                        Node* tmp = n;
                        n = n->next;
                        free(tmp);
                    }
                }
                free(table);
                return result;
            }
            curr = curr->next;
        }

        // Insert current element into hash table
        unsigned int hCurr = hashInt(nums[i]);
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->val = nums[i];
        newNode->index = i;
        newNode->next = table[hCurr];
        table[hCurr] = newNode;
    }

    // Free table if no solution is found (problem guarantees one exists)
    for (int j = 0; j < HASH_SIZE; j++) {
        Node* n = table[j];
        while (n != NULL) {
            Node* tmp = n;
            n = n->next;
            free(tmp);
        }
    }
    free(table);
    *returnSize = 0;
    return NULL;
}
