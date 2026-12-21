#include <stdlib.h>
#include <stdbool.h>

typedef struct Trie {
    struct Trie* children[26];
    bool isEnd;
} Trie;

Trie* trieCreate() {
    Trie* node = (Trie*)calloc(1, sizeof(Trie));
    return node;
}

void trieInsert(Trie* obj, char* word) {
    Trie* curr = obj;
    for (int i = 0; word[i] != '\0'; i++) {
        int idx = word[i] - 'a';
        if (!curr->children[idx]) {
            curr->children[idx] = trieCreate();
        }
        curr = curr->children[idx];
    }
    curr->isEnd = true;
}

bool trieSearch(Trie* obj, char* word) {
    Trie* curr = obj;
    for (int i = 0; word[i] != '\0'; i++) {
        int idx = word[i] - 'a';
        if (!curr->children[idx]) {
            return false;
        }
        curr = curr->children[idx];
    }
    return curr->isEnd;
}

bool trieStartsWith(Trie* obj, char* prefix) {
    Trie* curr = obj;
    for (int i = 0; prefix[i] != '\0'; i++) {
        int idx = prefix[i] - 'a';
        if (!curr->children[idx]) {
            return false;
        }
        curr = curr->children[idx];
    }
    return true;
}

void trieFree(Trie* obj) {
    if (!obj) {
        return;
    }
    for (int i = 0; i < 26; i++) {
        if (obj->children[i]) {
            trieFree(obj->children[i]);
        }
    }
    free(obj);
}
