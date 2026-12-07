#include <string.h>
#include <stdlib.h>
#include <stdio.h>
#include "murmur3.h"
#include "hashmap.h"

void key_storage_init(Key_Storage *ks) {
	ks->data = malloc(KEY_STORAGE_CAP);
	ks->capacity = KEY_STORAGE_CAP;
	ks->used = 0;
}


void key_storage_free(Key_Storage *ks) {
	free(ks->data);

	ks->data = NULL;
	ks->used = 0;
	ks->capacity = 0;
}

int key_storage_realloc(Key_Storage *ks) {
	if (ks == NULL || ks-> data == NULL) return -1;

	char *new_ptr = realloc(ks->data, ks->capacity * 2);

	if (new_ptr == NULL) return -1;
	
	ks->data = new_ptr;
	ks->capacity *= 2;

	return 0;
}

char *key_storage_write(Key_Storage *ks, const char *key) {
	size_t len = strlen(key) + 1;
	char *new_key_ptr;

	if (ks == NULL) {
		printf("key_storage_write: Key_Storage pointer is NULL");
		exit (1);
	}
	if (ks->used + len > ks->capacity && key_storage_realloc(ks) == -1) { 
		printf("key_storage_write: Cannot realloc memory for Key_Storage");
		exit(1);
	}

	new_key_ptr = strncpy(&ks->data[ks->used], key, len);
	ks->used += len;

	return new_key_ptr;
}

void hash_map_create(Hash_Map *hm) {
	// Init key storage
	key_storage_init(&hm->key_storage);
}

Bucket *bucket_find(Hash_Map *hm, const char *key) {
	char buf[128];
	unsigned int index;

	MurmurHash3_x64_128(key, strlen(key), SEED, &buf);

	index = (unsigned int)(*buf) % HASH_MAP_SIZE;

	return &(hm->buckets[index]);
}

void hash_map_set(Hash_Map *hm, const char* key, const void *data, Value_Type type) {
	// Finding a bucket and entry for data
	Bucket *b = bucket_find(hm, key);
	Entry *entry = &b->entries[b->count];

	// Adding key to storage and setting entry
	entry->key = key_storage_write(&hm->key_storage, key);
	entry->type = type;
	
	switch(type) {
		case T_INT:
			entry->value.i_val = *((int *)data);
		break;
		case T_DOUBLE:
			entry->value.d_val = *((double *)data);
		break;
		case T_CHAR:
			entry->value.c_val = *((char *)data);
		break;
	} 
	
	b->count++;
}

Entry *hash_map_get(Hash_Map *hm, const char *key) {
	Bucket *b = bucket_find(hm, key);
	Entry *entry;
	
	for (size_t i = 0; i < b->count; i++) {
		entry = &(b->entries[i]);
		
		if (strcmp(entry->key, key) == 0) return entry;
	}

	return NULL;
}

void hash_map_destroy(Hash_Map *hm) {
	key_storage_free(&hm->key_storage);
}

void entry_dump(Entry entry) {
	char val[64];

	switch(entry.type) {
		case T_INT:
			sprintf(val, "%d", entry.value.i_val);
		break;
		case T_DOUBLE:
			sprintf(val, "%lf", entry.value.d_val);
		break;
		case T_CHAR:
			val[0] = entry.value.c_val;
			val[1] = '\0';
		break;
	}

	printf("Entry { key: %s, value: %s }\n", entry.key, val);
}


void hash_map_dump(Hash_Map *hm) {
	Bucket *b;

	printf("Hash_Map dump:\n");
	printf("  Key_Storage: %lu used of %lu\n", hm->key_storage.used, hm->key_storage.capacity);
	printf("  Entries:\n");

	for (size_t i = 0; i < HASH_MAP_SIZE; i++) {
		b = &hm->buckets[i];

		for (size_t j = 0; j < b->count; j++) {
			printf("    ");
			entry_dump(b->entries[j]);
		}
	}
}
