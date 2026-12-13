#include <stdlib.h>
#include <stdio.h>
#include "data_storage/chunk.h"
#include "data_storage/data_storage.h"
#include "hm_index.h"
#include "hm.h"

// Public API
void hm_init(Hash_Map *hm) {
  hm_index_init(&hm->hm_index);
  ds_init(&hm->ds);
}

Entry *hm_get(Hash_Map *hm, const char *key) {
  return hm_index_get(&hm->hm_index, key);
}

void hm_set(Hash_Map *hm, const char *key, void *data, Value_Type type) {
  char *new_key_ptr;
  Cons_Chunk *data_ptr;
  Entry *entry = hm_get(hm, key);

  data_ptr = ds_append_cons_value(&hm->ds, data, type);    
  
  if (entry == NULL) {
    new_key_ptr = ds_append_key(&hm->ds, key);
    
    hm_index_append(&hm->hm_index, new_key_ptr, data_ptr);
  } else {
    hm_index_set(&hm->hm_index, entry->key, data_ptr); 
    ds_remove_cons_value(&hm->ds, entry->value);
  }
}

void hm_remove(Hash_Map *hm, const char *key) {
  Entry *entry = hm_get(hm, key);

  if (entry == NULL) {
    printf("hm_remove: Entry with \"%s\" key not found!\n", key);
    exit(1);
  }

  ds_remove_cons_value(&hm->ds, entry->value);
  hm_index_remove(&hm->hm_index, key);
}

void hm_free(Hash_Map *hm) {
  hm_index_free(&hm->hm_index);
  ds_free(&hm->ds);
}
