#ifndef DATA_STORAGE_H
#define DATA_STORAGE_H

#include "key_storage.h"
#include "chunk.h"


typedef struct {
  // Struct for storing keys
  Key_Storage key_storage;

  // Pool for consistant data a.k.a int, double, etc;
  Cons_Chunk_Pool pool;
} Data_Storage;

void ds_init(Data_Storage *);

char *ds_append_key(Data_Storage *, const char *);

Cons_Chunk *ds_append_cons_value(Data_Storage *, void *, Value_Type);

void ds_remove_cons_value(Data_Storage *, Cons_Chunk *);

void ds_free(Data_Storage *);

#endif // DATA_STORAGE_H
