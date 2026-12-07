#include <stdio.h>
#include "core/hashmap.h"

int main(void) {
	Hash_Map hm;
	int a = 15;
	double d = 1.25;
	char c = 'h';

	hash_map_create(&hm);

	hash_map_set(&hm, "a", &a, T_INT);
	hash_map_set(&hm, "d", &d, T_DOUBLE);
	hash_map_set(&hm, "c", &c, T_CHAR);

	// For some reason it prints invalid data, TODO
	hash_map_dump(&hm);

	hash_map_destroy(&hm);
	return 0;
}	
