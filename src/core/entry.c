#include <string.h>
#include <stdio.h>
#include "entry.h"

void entry_set(Entry *entry, const void *data, Value_Type type) {
  entry->type = type;
  memset(&entry->value, 0, sizeof(Value_Type));
  
  switch(type) {
    case T_INT:
      entry->value.i_val = *((int *)data);
    break;
    case T_DOUBLE:
      entry->value.d_val = *((double *)data);
    break;
    case T_CHAR:
      entry->value.c_val = *((char *)data);
    break;
  } 
}

void entry_dump(Entry entry) {
  char val[64];

  switch(entry.type) {
    case T_INT:
      sprintf(val, "%d", entry.value.i_val);
    break;
    case T_DOUBLE:
      sprintf(val, "%lf", entry.value.d_val);
    break;
    case T_CHAR:
      val[0] = entry.value.c_val;
      val[1] = '\0';
    break;
  }

  printf("Entry { key: %s, value: %s }\n", entry.key, val);
}

void entry_clear(Entry *entry) {
  entry->key = NULL;
  memset(&entry->value, 0, sizeof(Value_Type));
}
