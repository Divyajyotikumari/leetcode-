#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>

typedef struct {
    int key;
    int val;
    uint8_t state; // 0 = empty, 1 = occupied, 2 = tombstone
} HashSlot;

typedef struct {
    int* vals;
    int size;
    int capacity;

    HashSlot* table;
    int table_cap;
    int occupied; // occupied + tombstones
} RandomizedSet;

static uint32_t hash_int(int x) {
    uint32_t h = (uint32_t)x;
    h ^= h >> 16;
    h *= 0x7feb352dU;
    h ^= h >> 15;
    h *= 0x846ca68bU;
    h ^= h >> 16;
    return h;
}

static bool table_find(RandomizedSet* obj, int key, int* out_slot) {
    uint32_t mask = (uint32_t)(obj->table_cap - 1);
    uint32_t idx = hash_int(key) & mask;
    int first_tomb = -1;

    while (true) {
        HashSlot* slot = &obj->table[idx];
        if (slot->state == 0) {
            if (out_slot) *out_slot = (first_tomb != -1) ? first_tomb : (int)idx;
            return false;
        }
        if (slot->state == 2) {
            if (first_tomb == -1) first_tomb = (int)idx;
        } else if (slot->key == key) {
            if (out_slot) *out_slot = (int)idx;
            return true;
        }
        idx = (idx + 1) & mask;
    }
}

static void table_rehash(RandomizedSet* obj, int new_cap) {
    HashSlot* old_table = obj->table;
    int old_cap = obj->table_cap;

    obj->table = (HashSlot*)calloc((size_t)new_cap, sizeof(HashSlot));
    obj->table_cap = new_cap;
    obj->occupied = 0;

    uint32_t mask = (uint32_t)(new_cap - 1);
    for (int i = 0; i < old_cap; i++) {
        if (old_table[i].state == 1) {
            uint32_t idx = hash_int(old_table[i].key) & mask;
            while (obj->table[idx].state == 1) {
                idx = (idx + 1) & mask;
            }
            obj->table[idx].key = old_table[i].key;
            obj->table[idx].val = old_table[i].val;
            obj->table[idx].state = 1;
            obj->occupied++;
        }
    }
    free(old_table);
}

static void table_set(RandomizedSet* obj, int key, int val) {
    if ((obj->occupied + 1) * 10 >= obj->table_cap * 7) {
        table_rehash(obj, obj->table_cap * 2);
    }
    int slot_idx;
    if (table_find(obj, key, &slot_idx)) {
        obj->table[slot_idx].val = val;
    } else {
        HashSlot* slot = &obj->table[slot_idx];
        if (slot->state == 0) obj->occupied++;
        slot->key = key;
        slot->val = val;
        slot->state = 1;
    }
}

static bool table_erase(RandomizedSet* obj, int key) {
    int slot_idx;
    if (!table_find(obj, key, &slot_idx)) return false;
    obj->table[slot_idx].state = 2; // tombstone
    return true;
}

RandomizedSet* randomizedSetCreate() {
    RandomizedSet* obj = (RandomizedSet*)malloc(sizeof(RandomizedSet));
    obj->capacity = 16;
    obj->size = 0;
    obj->vals = (int*)malloc((size_t)obj->capacity * sizeof(int));

    obj->table_cap = 32;
    obj->occupied = 0;
    obj->table = (HashSlot*)calloc((size_t)obj->table_cap, sizeof(HashSlot));
    return obj;
}

bool randomizedSetInsert(RandomizedSet* obj, int val) {
    int slot_idx;
    if (table_find(obj, val, &slot_idx)) {
        return false;
    }

    if (obj->size == obj->capacity) {
        obj->capacity *= 2;
        obj->vals = (int*)realloc(obj->vals, (size_t)obj->capacity * sizeof(int));
    }

    int idx = obj->size++;
    obj->vals[idx] = val;
    table_set(obj, val, idx);
    return true;
}

bool randomizedSetRemove(RandomizedSet* obj, int val) {
    int slot_idx;
    if (!table_find(obj, val, &slot_idx)) {
        return false;
    }

    int remove_idx = obj->table[slot_idx].val;
    int last_idx = obj->size - 1;
    int last_val = obj->vals[last_idx];

    if (remove_idx != last_idx) {
        obj->vals[remove_idx] = last_val;
        table_set(obj, last_val, remove_idx);
    }

    obj->size--;
    table_erase(obj, val);
    return true;
}

int randomizedSetGetRandom(RandomizedSet* obj) {
    int idx = rand() % obj->size;
    return obj->vals[idx];
}

void randomizedSetFree(RandomizedSet* obj) {
    if (!obj) return;
    free(obj->vals);
    free(obj->table);
    free(obj);
}
