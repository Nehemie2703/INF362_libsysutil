#ifndef STRUTIL_H
#define STRUTIL_H

#include <stddef.h>
#include <stdbool.h>

size_t su_strlcpy (char *dst, const char *src, size_t dstsize);
size_t su_strlcat  (char *dst, const char *src, size_t dstsize);
int su_itoa (int val, char *buf, size_t bufsize, int base);
char *su_strtok_r (char *str, char delim, char **saveptr);
char *su_trim (char *str);
bool su_startswith(const char *str, const char *prefix);

#endif 