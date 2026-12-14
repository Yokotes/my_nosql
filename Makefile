CC=cc
CFLAGS=-Wextra -Wall 
STD=--std=c99
CORE_FILES=src/core/hash/murmur3.c src/core/hashmap.c src/core/hashmap_array.c

main: src/main.c
	${CC} ${CFLAGS} ${STD} ${CORE_FILES} -g src/main.c -o ./build/my_nosql 
