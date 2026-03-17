#include "hashmap.h"
#include <stdlib.h>
#include <string.h>

typedef enum { EMPTY, OCCUPIED, TOMBSTONE } entry_state_t;

typedef struct {
  char *key;
  void *value;
  entry_state_t state;
} hm_entry_t;

struct hashmap {
  hm_entry_t *entries;
  size_t capacity;
  size_t count;
  hm_free_function_t free_value;
};

// a simple but apparently really good hashing function
static unsigned long djb2_hash(const char *str) {
  unsigned long hash = 5381;
  int c;
  while ((c = *str++)) {
    hash = ((hash << 5) + hash) + c;
  }
  return hash;
}

// my own simple strdup
static char *copy_string(const char *s) {
  if (s == NULL)
    return NULL;

  size_t len = strlen(s) + 1; // care for null terminator '\0'

  char *new_str = malloc(len);

  if (new_str) {
    memcpy(new_str, s, len);
  }

  return new_str;
}

// maintain the load factor by doubling the capacity
static int hm_resize(hashmap_t *map) {
  size_t old_capacity = map->capacity;
  hm_entry_t *old_entries = map->entries;

  size_t new_capacity = old_capacity * 2;
  // use calloc to remove possible garbage data -> reset all buckets to EMPTY
  hm_entry_t *new_entries = calloc(new_capacity, sizeof(hm_entry_t));
  if (!new_entries)
    return -1;

  map->entries = new_entries;
  map->capacity = new_capacity;
  map->count = 0; // will be incremented by hm_set calls below

  // re-insert into the new array
  for (size_t i = 0; i < old_capacity; i++) {
    if (old_entries[i].state == OCCUPIED) {
      hm_set(map, old_entries[i].key, old_entries[i].value);

      // free keys, because hm_set internally makes a new copy
      free(old_entries[i].key);
    }
  }

  free(old_entries);
  return 0;
}

hashmap_t *hm_create(size_t initial_capacity, hm_free_function_t free_value) {
  hashmap_t *map = malloc(sizeof(hashmap_t));
  if (!map)
    return NULL;

  // safe-guard against stupidity
  map->capacity = (initial_capacity > 0) ? initial_capacity : 16;
  map->count = 0;
  map->free_value = free_value;
  map->entries = calloc(map->capacity, sizeof(hm_entry_t));

  if (!map->entries) {
    free(map);
    return NULL;
  }
  return map;
}

void hm_destroy(hashmap_t *map) {
  for (size_t i = 0; i < map->capacity; i++) {
    if (map->entries[i].state == OCCUPIED) {
      free(map->entries[i].key);
      if (map->free_value) // use custom free function for values
        map->free_value(map->entries[i].value);
    }
  }
  free(map->entries);
  free(map);
}

int hm_set(hashmap_t *map, const char *key, void *value) {
  // grow if load factor > 0.7
  if (map->count >= map->capacity * 0.7) {
    if (hm_resize(map) != 0)
      return -1;
  }

  unsigned long hash = djb2_hash(key);
  size_t index = hash % map->capacity;

  // linear probing approach: on collision move to next unoccupied index
  while (map->entries[index].state == OCCUPIED) {
    // when same key, replace the current value by the new one
    if (strcmp(map->entries[index].key, key) == 0) {
      if (map->free_value) { // free current value
        map->free_value(map->entries[index].value);
      }
      map->entries[index].value = value;
      return 0; // done successfully
    }
    index = (index + 1) % map->capacity;
  }

  // found an EMPTY or TOMBSTONE slot that can be used
  map->entries[index].key = copy_string(key);
  map->entries[index].value = value;
  map->entries[index].state = OCCUPIED;
  map->count++;
  return 0;
}

void *hm_get(hashmap_t *map, const char *key) {
  unsigned long hash = djb2_hash(key);
  size_t index = hash % map->capacity;

  // Stop at EMPTY only, look over TOMBSTONE's
  while (map->entries[index].state != EMPTY) {
    if (map->entries[index].state == OCCUPIED &&
        strcmp(map->entries[index].key, key) == 0) {
      return map->entries[index].value;
    }
    index = (index + 1) % map->capacity;
  }
  return NULL;
}

size_t hm_length(hashmap_t *map) { return map->count; }

int hm_delete(hashmap_t *map, const char *key) {
  unsigned long hash = djb2_hash(key);
  size_t index = hash % map->capacity;

  size_t start_index = index;
  while (map->entries[index].state != EMPTY) {
    if (map->entries[index].state == OCCUPIED &&
        strcmp(map->entries[index].key, key) == 0) {

      free(map->entries[index].key);
      if (map->free_value) {
        map->free_value(map->entries[index].value);
      }

      map->entries[index].key = NULL;
      map->entries[index].value = NULL;
      map->entries[index].state = TOMBSTONE; // important so previsouly stored
                                             // collisions can still be found
      map->count--;

      return 0;
    }
    index = (index + 1) % map->capacity;

    // shouldn't ever be necessary, but can't hurt to stop after one full wrap
    if (index == start_index)
      break;
  }
  return -1;
}

const char **hm_get_keys(hashmap_t *map) {
  // calloc already puts NULL in the last entry
  const char **keys = calloc(map->count + 1, sizeof(char *));
  if (!keys)
    return NULL;

  // point each keys entry to one occupied key
  size_t key_index = 0;
  for (size_t i = 0; i < map->capacity; i++) {
    if (map->entries[i].state == OCCUPIED) {
      keys[key_index] = map->entries[i].key;
      key_index++;
    }
  }

  return keys;
}
