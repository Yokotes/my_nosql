#ifndef DEBUG_H
#define DEBUG_H

#include <stdio.h>
#include <string.h>
#include "hm_index.h"
#include "hm.h"

void cchunk_to_cstr(Cons_Chunk *cchunk, char *buf) {
  switch(cchunk->type) {
    case T_NULL:
      sprintf(buf, "NULL");
      break;
    case T_INT:
      sprintf(buf, "%llu", cchunk->data.i_val); 
      break;
    case T_DOUBLE:
      sprintf(buf, "%Lf", cchunk->data.d_val);
      break;
    case T_CHAR:
      buf[0] = cchunk->data.c_val;
      buf[1] = '\0';
      break;
  }
}

void hm_dump(Hash_Map *hm) {
  Hash_Map_Index *hm_index;
  Bucket *bucket;
  Entry *entry;
  char buf[64];

  if (hm == NULL) {
    printf("hm_dump: No Hash_Map provided!\n");
    return;
  }

  hm_index = &hm->hm_index;

  printf("Hash_Map %p dump info:\n", (void *)hm);

  FOREACH_BUCKET(hm_index, bucket) {
    FOREACH_ENTRY(bucket, entry) {
      cchunk_to_cstr(entry->value, buf);
      printf("  %s => %s\n", entry->key, buf);
    }
  }
}

#endif // DEBUG_H
