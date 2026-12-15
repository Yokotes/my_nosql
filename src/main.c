#include <stdio.h>
#include "core/hashmap.h"
#include "core/debug.h"

//void print_item(char *item, size_t index, size_t count) {
  //(void)index;
//
  //printf("%s", item);
  //
  //if (index < count - 1) printf(", ");
//}
//
//void print_array(Hash_Map *hm) {
  //printf("[");
  //hashmap_array_foreach(hm, &print_item);
  //printf("]\n");
//}

int main(void) {
  Hash_Map hm;
  Hash_Map child_hm;

  hashmap_init(&hm);
  hashmap_init(&child_hm);

  hashmap_set_value(&hm, "user", "test");
  hashmap_set_value(&hm, "password", "1111");
  hashmap_set_child(&hm, "passport_info", &child_hm);
  
  hashmap_set_value(&child_hm, "series", "7777");
  hashmap_set_value(&child_hm, "number", "000 000");

  hashmap_dump(&hm);
  hashmap_dump(&child_hm);

  hashmap_remove_entry(&hm, "passport_info");
  hashmap_dump(&hm);

  hashmap_free(&hm);
  hashmap_free(&child_hm);

  return 0;
} 
