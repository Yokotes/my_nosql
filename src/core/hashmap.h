#pragma once

#include <stddef.h>

#define HASH_MAP_SIZE 1000
#define BUCKET_SIZE 10
#define KEY_STORAGE_CAP 64
#define SEED 1

typedef enum {
	T_INT,
	T_DOUBLE,
	T_CHAR
} Value_Type;

typedef struct {
	union {
		int i_val;
		double d_val;
		char c_val;
	} value;
	Value_Type type;
	char *key;
} Entry;

typedef struct {
	char *data;
	size_t used;
	size_t capacity;
} Key_Storage;

typedef struct {
	Entry entries[BUCKET_SIZE];
	size_t count;
} Bucket;

typedef struct {
	Bucket buckets[HASH_MAP_SIZE];
	Key_Storage key_storage;
} Hash_Map;

void hash_map_create(Hash_Map *hm);

void hash_map_set(Hash_Map *hm, const char* key, const void *data, Value_Type type); 

Entry *hash_map_get(Hash_Map *hm, const char *key);

void hash_map_destroy(Hash_Map *hm);

void hash_map_dump(Hash_Map *hm);

void entry_dump(Entry entry);
