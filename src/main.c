#include <stdio.h>
#include "core/hashmap.h"
#include "core/hashmap_array.h"
#include "fs/json.h"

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
  Hash_Map child;

  hashmap_init(&hm);
  hashmap_init(&child);

  //hashmap_set_value(&hm, "user", "test");
  //hashmap_set_value(&hm, "password", "1111");
  hashmap_set_value(&child, "data", "123");

  hashmap_set_child(&hm, "child", &child);

  //json_write_root(&hm);
  json_read_root(&hm);

  hashmap_free(&hm);

  return 0;
} 
