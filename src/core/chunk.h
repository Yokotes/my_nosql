#pragma once

typedef enum {
  T_NULL,
  T_INT,
  T_DOUBLE,
  T_CHAR,
} Value_Type;

typedef struct Cons_Chunk {
  struct Cons_Chunk *next;
  Value_Type type;
  union {
    char c_val;
    long long i_val;
    long double d_val;
  } data;
} Cons_Chunk;
