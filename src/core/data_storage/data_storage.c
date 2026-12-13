#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "key_storage.h"
#include "chunk.h"
#include "data_storage.h"

// Public API
void ds_init(Data_Storage *ds) {
  ks_init(&ds->key_storage);
  cchunk_pool_init(&ds->pool);
}

char *ds_append_key(Data_Storage *ds, const char *key) {
  return ks_write(&ds->key_storage, key);
}

Cons_Chunk *ds_append_cons_value(Data_Storage *ds, void *data, Value_Type type) {
  Cons_Chunk *cchunk = cchunk_pool_alloc(&ds->pool);

  // Setting cchunk value;
  cchunk->type = type;
  switch(type) {
    case T_NULL:
    break;
    case T_INT:
      cchunk->data.i_val = *(long long *) data;
    break;
    case T_DOUBLE:
      cchunk->data.d_val = *(double *) data;
    break;
    case T_CHAR:
      cchunk->data.c_val = *(char *) data;
    break;
  }

  return cchunk;
}

void ds_remove_cons_value(Data_Storage *ds, Cons_Chunk *cchunk) {
  Cons_Chunk *first_chunk = ds->pool.free_chunks;

  memset(&cchunk->data, 0, sizeof(cchunk->data));
  cchunk->type = T_NULL;
  cchunk->next = first_chunk;

  ds->pool.free_chunks = cchunk;
}

void ds_free(Data_Storage *ds) {
  ks_free(&ds->key_storage);
  cchunk_pool_free(&ds->pool);
}
