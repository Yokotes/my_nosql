#include <stdio.h>
#include "core/entry.h"

int main(void) {
	char *text = "Hello world!";
	char *new_text = "Hi, I'm new text!";
	int abc = 200;	
	
	entry_table_set("greetings", text, sizeof(text));
	entry_table_set("2", &abc, sizeof(int));
	
	printf("Key: 'greetings', Data: %s\n", (char *)entry_table_get("greetings")->data);
	
	entry_table_set("greetings", new_text, sizeof(new_text));

	printf("Key: 'greetings', Data: %s\n", (char *)entry_table_get("greetings")->data);

	return 0;
}	
