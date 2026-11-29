#ifndef WCPY_H
#define WCPY_H

#include <stddef.h>
#include <string.h>

// https://ntechv.github.io/impstrc_s.html

static inline int wcpy(char *dest, size_t size, const char *source) {
  size_t len = strlen(source);

  if (len >= size) {
    return -1; // Not enough room for the string and its '\0'
  }

  memcpy(dest, source, len + 1);
  return 0;
}

#endif
