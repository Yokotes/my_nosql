#ifndef HM_H
#define HM_H

#include "hm_index.h"
#include "data_storage/data_storage.h"

typedef struct {
  Hash_Map_Index hm_index;
  Data_Storage ds;
} Hash_Map;

void hm_init(Hash_Map *); 

Entry *hm_get(Hash_Map *, const char *);

void hm_set(Hash_Map *, const char *, void *data, Value_Type);

void hm_remove(Hash_Map *, const char *);

void hm_free(Hash_Map *);

#endif // HM_H
