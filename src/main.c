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
  Hash_Map child_hm;
  Hash_Map users;
  Hash_Map someone;

  hashmap_init(&hm);
  hashmap_init(&child_hm);
  hashmap_init(&someone);
  hashmap_init(&users);

  hashmap_array_init(&users);

  hashmap_set_value(&hm, "user", "test");
  hashmap_set_value(&hm, "password", "1111");
  hashmap_set_child(&hm, "passport_info", &child_hm);
  hashmap_set_child(&hm, "users", &users);
  
  hashmap_set_value(&child_hm, "series", "7777");
  hashmap_set_value(&child_hm, "number", "000 000");

  hashmap_set_value(&someone, "name", "Mr. X");

  hashmap_array_push_value(&users, "myself");
  hashmap_array_push_value(&users, "friend");
  hashmap_array_push_child(&users, &someone);

  // json_write_root(&hm);
  json_read_root(&hm);

  hashmap_free(&hm);
  hashmap_free(&child_hm);
  hashmap_free(&users);
  hashmap_free(&someone);

  return 0;
} 
