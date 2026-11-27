CC=gcc
CFLAGS=-Wextra -Wall -pedantic
STD=--std=c99
ENGINE_FILES=src/engine/murmur3.c src/engine/entry.c 

main: src/main.c
	${CC} ${CFLAGS} ${STD} src/main.c ${ENGINE_FILES} -o build/my_nosql
