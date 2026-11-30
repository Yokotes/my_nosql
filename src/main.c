#include <stdio.h>
#include "core/entry.h"

int main(void) {
	int test = get_table_index("Hello World");

	printf("%d\n", test);	

	return 0;
}
