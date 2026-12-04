#include <stdio.h>
#include "common/byte_buffer.h"

int main(void) {
	Byte_Buffer bb;
	char *hello_ptr, *some_ptr;
	int *not_char_ptr;
	int rand_int = 256;

	byte_buffer_init(&bb);
	
	hello_ptr = (char *)byte_buffer_write(&bb, "Hello World!", 13);
	some_ptr = (char *)byte_buffer_write(&bb, "Some string data", 17);
	not_char_ptr = (int *)byte_buffer_write(&bb, &rand_int, sizeof(int));

	printf("%s\n", hello_ptr);
	printf("%s\n", some_ptr);
	printf("%d\n", *not_char_ptr);

	byte_buffer_free(&bb);

	return 0;
}	
