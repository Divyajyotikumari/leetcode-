#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 20011 // Prime number for low collisions

typedef struct IndexNode {
    int strIdx;
    struct IndexNode* next;
} IndexNode;

typedef struct Group {
    char* key;
    int count;
    IndexNode* head;
    struct Group* next;
} Group;

// Fast FNV-1a hash
unsigned int hashStr(const char* s) {
    unsigned int h = 2166136261u;
    while (*s) {
        h ^= (unsigned char)(*s++);
        h *= 16777619u;
    }
    return h % TABLE_SIZE;
}

// O(L) counting sort for lowercase English letters
void sortKey(const char* src, char* dst) {
    int freq[26] = {0};
    for (int i = 0; src[i] != '\0'; i++) {
        freq[src[i] - 'a']++;
    }
    int pos = 0;
    for (int c = 0; c < 26; c++) {
        while (freq[c]-- > 0) {
            dst[pos++] = (char)('a' + c);
        }
    }
    dst[pos] = '\0';
}

/**
 * Return an array of arrays of size *returnSize.
 * The sizes of the arrays are returned as *returnColumnSizes array.
 * Note: Both returned array and *columnSizes array must be malloced, assume caller calls free().
 */
char*** groupAnagrams(char** strs, int strsSize, int* returnSize, int** returnColumnSizes) {
    Group** table = (Group**)calloc(TABLE_SIZE, sizeof(Group*));
    Group** groups = (Group**)malloc(strsSize * sizeof(Group*));
    int groupCount = 0;

    // Group strings using the hash map
    for (int i = 0; i < strsSize; i++) {
        int len = strlen(strs[i]);
        char* key = (char*)malloc((len + 1) * sizeof(char));
        sortKey(strs[i], key);

        unsigned int h = hashStr(key);
        Group* g = table[h];

        while (g != NULL && strcmp(g->key, key) != 0) {
            g = g->next;
        }

        if (g == NULL) {
            g = (Group*)malloc(sizeof(Group));
            g->key = key;
            g->count = 0;
            g->head = NULL;
            g->next = table[h];
            table[h] = g;
            groups[groupCount++] = g;
        } else {
            free(key); // Already have this key in the group
        }

        IndexNode* node = (IndexNode*)malloc(sizeof(IndexNode));
        node->strIdx = i;
        node->next = g->head;
        g->head = node;
        g->count++;
    }

    // Allocate exact-sized result arrays once
    char*** result = (char***)malloc(groupCount * sizeof(char**));
    *returnColumnSizes = (int*)malloc(groupCount * sizeof(int));
    *returnSize = groupCount;

    for (int i = 0; i < groupCount; i++) {
        Group* g = groups[i];
        (*returnColumnSizes)[i] = g->count;
        result[i] = (char**)malloc(g->count * sizeof(char*));

        int j = 0;
        IndexNode* curr = g->head;
        while (curr != NULL) {
            result[i][j++] = strs[curr->strIdx];
            IndexNode* tmp = curr;
            curr = curr->next;
            free(tmp);
        }

        free(g->key);
        free(g);
    }

    free(groups);
    free(table);

    return result;
}
