#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "hashmap_array.h"

#define INT_TO_CSTR(i, out) (sprintf((out), "%ld", (i))) 

void hashmap_array_clear(Hash_Map *hm) {
  memset(hm->buckets, 0, hm->capacity * sizeof(Bucket));
  hm->stored = 0;
}

void hashmap_array_init(Hash_Map *hm) {
  hashmap_array_clear(hm);
  hm->is_array = true;
}

Entry hashmap_array_at(Hash_Map *hm, size_t index) {
  char key[KEY_SIZE];
  Entry found;

  if (index >= hm->stored) {
    printf("hashmap_array_at: index out of range!\n");
    exit(1);
  }
  
  INT_TO_CSTR(index, key);
  found = *hashmap_get_entry(hm, key);

  return found;
}

void hashmap_array_push_value(Hash_Map *hm, char *value) {
  char key[KEY_SIZE];

  INT_TO_CSTR(hm->stored, key);
  hashmap_set_value(hm, key, value);
}

void hashmap_array_push_child(Hash_Map *hm, Hash_Map *child) {
  char key[KEY_SIZE];

  INT_TO_CSTR(hm->stored, key);
  hashmap_set_child(hm, key, child);
}

void hashmap_array_unshift(Hash_Map *hm, char *value) {
  char key[KEY_SIZE], prev_key[KEY_SIZE];
  Entry *entry;
  
  hashmap_array_push_value(hm, "NULL");

  for (size_t i = hm->stored - 1; i > 0; i--) {
    INT_TO_CSTR(i - 1, key);
    INT_TO_CSTR(i, prev_key);

    entry = hashmap_get_entry(hm, key);
    hashmap_set_value(hm, prev_key, entry->value.data);
  }
  
  hashmap_set_value(hm, "0", value);
}

Entry hashmap_array_pop(Hash_Map *hm) {
  char key[KEY_SIZE];
  Entry popped;

  INT_TO_CSTR(hm->stored - 1, key);
  popped = *hashmap_get_entry(hm, key);
  hashmap_remove_entry(hm, key);

  return popped;
}

Entry hashmap_array_shift(Hash_Map *hm) {
  char key[KEY_SIZE], next_key[KEY_SIZE];
  Entry shifted, *next_entry;

  shifted = *hashmap_get_entry(hm, "0");  

  for (size_t i = 0; i < hm->stored - 1; i++) {
    INT_TO_CSTR(i, key);
    INT_TO_CSTR(i + 1, next_key);
  
    next_entry = hashmap_get_entry(hm, next_key);
    hashmap_set_value(hm, key, next_entry->value.data);
  }

  hashmap_remove_entry(hm, next_key);

  return shifted;
}

void hashmap_array_foreach(Hash_Map *hm, void (*cb)(char *item, size_t index, size_t count)) {
  Entry entry;

  for (size_t i = 0; i < hm->stored; i++) {
    entry = hashmap_array_at(hm, i);
    cb(entry.value.data, i, hm->stored);
  }
}

