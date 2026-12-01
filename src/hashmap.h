#ifndef HASHMAP_H
#define HASHMAP_H

#include <stdint.h>
#include <stddef.h>

#define HASHMAP_ITEMARR_SIZE 512
#define HASHMAP_COLLARR_SIZE 512
#define HASHMAP_RESIZE_FACTOR 2
#define HASHMAP_MAX_LOAD 0.5

#define HASHMAP_UNIQUE_KEY_IDX_AMM 128
#define HASHMAP_UNIQUE_KEY_CHAR_SIZE 32

#define HASHMAP_NO_IDX -1

typedef struct _HashMapValue {
    void* value;
    size_t value_size;
} HashMapValue;

typedef struct _HashMapItem {
    int64_t next_idx; // autos to -1
    const char* key;
    HashMapValue value;
} HashMapItem;

typedef struct _HashMap {
    HashMapItem item_arr[HASHMAP_ITEMARR_SIZE];
    HashMapItem* collision_arr;
    size_t collision_arr_size;
    size_t collision_arr_count;
    size_t last_deleted_col_idx;
    // TODO -- UNIQUE HASHMAP KEYS
    //char 
} HashMap;

HashMap* HashMap_init();
void HashMap_free(HashMap* m);
int  HashMap_set(HashMap* m, const char* key, void* value, size_t value_size);
HashMapItem* HashMap_get(HashMap* m, const char* key);
void HashMap_listKeys(HashMap* m, char* output);
#endif