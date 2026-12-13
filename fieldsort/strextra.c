
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdarg.h>

#include "strextra.h"

#define maybe_realloc(arr, items, cap)		\
  do {						\
    if (items >= cap) {				\
      cap *= 2;					\
      arr = realloc				\
	(arr, cap * sizeof(typeof(*arr)));	\
    }						\
  } while (0)					\

char *ltrim(char *s)
{
  size_t size = 0;
  char *sdup = strdup(s);
  char *notspace = sdup;
  char *sbeg = sdup;

  while (isspace(*notspace)) notspace++;
  while ((*sbeg++ = *notspace++)) size++;
  return sdup;
}

char *rtrim(char *s)
{
  char *sdup = strdup(s);
  char *end = sdup;
  while (*end) end++;
  while (isspace(*--end));
  end++;
  *end = '\0';
  return sdup;
}

char *trim(char *s)
{
  return rtrim(ltrim(s));
}

char **splitstream(FILE *stream, char sep)
{
  size_t strcap = 500;
  size_t arrcap = 500;
  size_t strc = 0;
  size_t arrc = 0;
  char *str = malloc(strcap * sizeof(char));
  char **arr = malloc(arrcap * sizeof(str));
  char *sp = str;
  char **arrp = arr;

  char c;
  while ((c = fgetc(stream)) != EOF) {
    if (sep == c) {
      *sp = '\0';
      maybe_realloc(arr, arrc, arrcap);

      *arrp = str;
      arrp++, arrc++;

      str = malloc(strcap * sizeof(char));
      strc = 0;
      sp = str;
      continue;
    }
    *sp = c;
    sp++, strc++;
    maybe_realloc(str, strc, strcap);
  }
  maybe_realloc(arr, arrc, arrcap);
  size_t str_size = strlen(str) - 1;
  if (str[str_size] == '\n')
    str[str_size] = '\0';
  *arrp = str;
  return arr;
}
