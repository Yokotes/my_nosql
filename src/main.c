#include <stdio.h>
#include "core/hm.h"

int main(void) {
  Hash_Map hm;
  int a = 15;
  double d = 1.25;
  char c = 'h';

  hm_init(&hm);

  hm_set(&hm, "a", &a, T_INT);
  hm_set(&hm, "d", &d, T_DOUBLE);
  hm_set(&hm, "c", &c, T_CHAR);

  Entry *entry = hm_get(&hm, "a");

  printf("Entry with key %s and value %lld \n", entry->key, entry->value->data.i_val);
  
  hm_free(&hm);

  return 0;
} 
