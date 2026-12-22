#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "hashmap_array.h"
#include "database.h"

// PRIVATE API
void database_init(Database *db) {
  hashmap_init(&db->root);
  db->children = NULL;
}

Hash_Map *database_create_child_hashmap(Database *db) {
  Hash_Map *created;

  created = malloc(sizeof(Hash_Map));

  if (created == NULL) {
    printf("database_create_child_hashmap: cannot allocate memory!\n");
    exit(1);
  }

  created->next = db->children;
  db->children = created;

  return created;
}

Hash_Map *database_create_child_array(Database *db) {
  Hash_Map *array;

  array = database_create_child_hashmap(db);

  hashmap_array_init(array);
  
  return array;
}

char *database_get_value(Database *, char *);

void database_set_value(Database *, char *, char *);

void database_free(Database *db) {
  Hash_Map *tmp, *hm = db->children;

  while (hm != NULL) {
    tmp = hm->next;
    hashmap_free(hm);
    hm = tmp;
  }

  hashmap_free(&db->root);
}
