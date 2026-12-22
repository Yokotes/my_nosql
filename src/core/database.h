#ifndef DATABASE_H
#define DATABASE_H

#include "hashmap.h"

typedef struct {
  Hash_Map root;
  Hash_Map *children;
} Database;

void database_init(Database *);

Hash_Map *database_create_child_hashmap(Database *);

Hash_Map *database_create_child_array(Database *);

char *database_get_value(Database *, char *);

void database_set_value(Database *, char *, char *);

void database_free(Database *);

#endif // DATABASE_H
