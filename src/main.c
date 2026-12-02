#include <stdio.h>
#include "core/entry.h"

int main(void) {
	char *text = "Hello world!";
	int a = 1, b = 2, c = 3;
	
	entry_table_set("greetings", text, T_STRING); 
	entry_table_set("a", &a, T_NUMBER); 
	entry_table_set("b", &b, T_NUMBER); 
	entry_table_set("c", &c, T_NUMBER); 

	entry_table_dump();

	return 0;
}	
