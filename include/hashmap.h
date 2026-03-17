#ifndef HASHMAP_H
#define HASHMAP_H

#include <stddef.h>

typedef struct hashmap hashmap_t;
typedef void (*hm_free_function_t)(void *data);

// initial_capacity: How many buckets to start with
// free_value: free function for the used value type, for simple types use free
hashmap_t *hm_create(size_t initial_capacity, hm_free_function_t free_value);

// frees the hashmap and all entries using the callbacks provided in hm_create.
void hm_destroy(hashmap_t *map);

// CRUD Operations

// returns 0 on success, -1 on failure (e.g. on out of memory)
int hm_set(hashmap_t *map, const char *key, void *value);

// returns the value pointer or NULL if not found
void *hm_get(hashmap_t *map, const char *key);

// removes the key and it's value and frees the memory
int hm_delete(hashmap_t *map, const char *key);

size_t hm_length(hashmap_t *map);

// returns an array of char* to copies of each key
const char **hm_get_keys(hashmap_t *map);

#endif
