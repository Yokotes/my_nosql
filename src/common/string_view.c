#include "string_view.h"

String_View string_view_chop_until(String_View src, char ch) {
  String_View result = {
    .data = src.data,
    .count = 0
  };

  for (size_t i = 0; i < src.count; i++) {
    if (src.data[i] == ch) {
      result.count = i;
      break;
    }
  }

  return result;
}
