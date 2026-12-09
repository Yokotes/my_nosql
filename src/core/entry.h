#pragma once

typedef enum {
  T_INT,
  T_DOUBLE,
  T_CHAR
} Value_Type;

typedef struct {
  char *key;
  Value_Type type;
  union {
    int i_val;
    double d_val;
    char c_val;
  } value;
} Entry;

void entry_set(Entry *, const void *, Value_Type);

void entry_dump(Entry);

void entry_clear(Entry *);
