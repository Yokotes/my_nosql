#ifndef STRING_VIEW_H
#define STRING_VIEW_H

#include <stddef.h>

#define SV_Format "%.*s"

#define SV_Args(sv) (int)(sv).count, (sv).data

typedef struct {
  char *data;
  size_t count;
} String_View;

String_View string_view_chop_until(String_View, char);

#endif // STRING_VIEW_H
