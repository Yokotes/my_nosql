#include <stdio.h>
#include "core/hashmap.h"
#include "core/hashmap_array.h"
#include "core/debug.h"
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
  Entry *entry;

  hashmap_init(&hm);

  //json_write_root(&hm);
  json_read_root(&hm);

  hashmap_dump(&hm);

  entry = hashmap_get_entry(&hm, "child");

  if (entry != NULL) 
    hashmap_dump(entry->value.child);

  hashmap_free(&hm);

  return 0;
} 
