#ifndef HASHMAP_ARRAY_H
#define HASHMAP_ARRAY_H

#include "hashmap.h"

// Simple dynamic array impementation based on hashmap cause I'm lazy to create a new data structure;

void hashmap_array_init(Hash_Map *);

void hashmap_array_push_value(Hash_Map *, char *);

void hashmap_array_push_child(Hash_Map *, Hash_Map *);

void hashmap_array_unshift(Hash_Map *, char *);

Entry hashmap_array_pop(Hash_Map *);

Entry hashmap_array_shift(Hash_Map *);

Entry hashmap_array_at(Hash_Map *, size_t);

void hashmap_array_foreach(Hash_Map *, void (*cb)(char *, size_t, size_t));

void hashmap_array_clear(Hash_Map *);

#endif // HASHMAP_ARRAY_H
