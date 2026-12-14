#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "hashmap_array.h"

void hashmap_array_push(Hash_Map *hm, const char *value) {
  char key[64];

  sprintf(key, "%ld", hm->stored);
  hashmap_set_value(hm, key, value);
}

void hashmap_array_unshift(Hash_Map *hm, const char *value) {
  char last_elem_key[64], entry_key[64], prev_entry_key[64];
  Entry *last_elem, *prev_entry;

  // Copying value for the last element;
  sprintf(last_elem_key, "%ld", hm->stored - 1); 
  last_elem = hashmap_get_value(hm, last_elem_key);

  hashmap_array_push(hm, last_elem->value); 

  // Shifting elements;
  for (size_t i = hm->stored - 2; i > 0; i--) {
    sprintf(entry_key, "%ld", i);
    sprintf(prev_entry_key, "%ld", i - 1);

    prev_entry = hashmap_get_value(hm, prev_entry_key);
    hashmap_set_value(hm, entry_key, prev_entry->value);
  }

  // Setting value for the first element;
  hashmap_set_value(hm, "0", value);
}

Entry hashmap_array_pop(Hash_Map *hm) {
  char key[64];
  Entry popped;

  sprintf(key, "%ld", hm->stored - 1);
  popped = *hashmap_get_value(hm, key);
  hashmap_remove_value(hm, key);

  return popped;
}

Entry hashmap_array_shift(Hash_Map *hm) {
  char last_elem_key[64], elem_key[64], next_elem_key[64];
  Entry shifted, *next_elem;

  // Copying first element;
  shifted = *hashmap_get_value(hm, "0");

  // Shifting elements;
  for (size_t i = 0; i < hm->stored - 2; i++) { 
    sprintf(elem_key, "%ld", i);
    sprintf(next_elem_key, "%ld", i - 1);

    next_elem = hashmap_get_value(hm, next_elem_key);
    hashmap_set_value(hm, elem_key, next_elem->value);
  }

  // Removing last element;
  sprintf(last_elem_key, "%ld", hm->stored - 1);
  hashmap_remove_value(hm, last_elem_key);

  return shifted; 
}

Entry hashmap_array_at(Hash_Map *hm, size_t index) {
  char key[64];

  if (index >= hm->stored) {
    printf("hashmap_array_at: index out of range!\n");
    exit(1);
  }

  sprintf(key, "%lu", index);

  return *hashmap_get_value(hm, key);
}

void hashmap_array_clear(Hash_Map *hm) {
  memset(hm->buckets, 0, hm->capacity * sizeof(Bucket));
  hm->stored = 0;
}
