#ifndef HASHMAP_ARRAY_H
#define HASHMAP_ARRAY_H

#include "hashmap.h"

// Simple dynamic array impementation based on hashmap cause I'm lazy to create a new data structure;

void hashmap_array_push(Hash_Map *, const char *);

void hashmap_array_unshift(Hash_Map *, const char *);

Entry hashmap_array_pop(Hash_Map *);

Entry hashmap_array_shift(Hash_Map *);

Entry hashmap_array_at(Hash_Map *, size_t);

void hashmap_array_clear(Hash_Map *);

#endif // HASHMAP_ARRAY_H
