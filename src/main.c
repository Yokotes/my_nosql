#include <stdio.h>
#include "core/hashmap.h"

int main(void) {
  Hash_Map hm;
  int a = 15;
  double d = 1.25;
  char c = 'h';

  hash_map_init(&hm);

  hash_map_set(&hm, "a", &a, T_INT);
  hash_map_set(&hm, "d", &d, T_DOUBLE);
  hash_map_set(&hm, "c", &c, T_CHAR);

//  hash_map_remove(&hm, "a");

  hash_map_dump(&hm);
  
//  printf("Key_Storage: %s\n", hm.key_storage.data);

  hash_map_destroy(&hm);
  return 0;
} 
