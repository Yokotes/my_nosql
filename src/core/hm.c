#include "chunk.h"
#include "data_storage.h"
#include "hm_index.h"
#include "hm.h"

// Public API
void hm_init(Hash_Map *hm) {
  hm_index_init(hm->hm_index);
  ds_init(hm->ds);
}

Entry hm_get(Hash_Map *hm, const char *key) {
  return hm_index_get(hm->hm_index, key);
}

void hm_set(Hash_Map *hm, const char *key, void *data, Value_Type type) {
  char *key;
  Cons_Chunk *data_ptr;
  Entry entry = hm_get(hm, key);

  if (entry == NULL) {
    key = ds_append_key(hm->ds, key);
    data_ptr = ds_append_value(hm->ds, data, type);  
    
    hm_index_append(hm->hm_index, key, data_ptr);
  } else {
    data_ptr = ds_append_value(hm->ds, data, type);    
   
    hm_index_set(hm->hm_index, key, data_ptr); 
    ds_remove_value(hm->ds, entry.val_ptr);
  }
}

void hm_free(Hash_Map *hm) {
  hm_index_free(hm->hm_index);
  ds_free(hm->ds);
}
