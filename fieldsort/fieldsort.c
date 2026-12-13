
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#include "libextra.h"

#define push(list, el)						\
  do {								\
    if (list.size >= list.cap) {				\
      if (list.cap == 0)					\
	list.cap = 256;						\
      else							\
	list.cap *= 2;						\
      list.items = realloc(list.items,				\
			   list.cap * sizeof(list.items));	\
    }								\
    list.items[list.size++] = el;				\
  } while (false)						\

typedef struct {
  int beg;
  int end;
  char opt[5];
} Field;

typedef struct {
  Field *items;
  size_t size;
  size_t cap;
} FieldList;

// fieldsort [opts] fbeg,fend [opts] [opts] fbeg,fend [opts]
int main(int argc, char *argv[])
  {
    FieldList fields = {0};
    Field field = {0};

    while (--argc > 0 && argv++) {
      if (**argv != '-') {
	unsigned char *sp;
	int tmp = 0;
	int mag = 1;

	sp = *argv + strlen(*argv);
	while (*--sp)
	  if (*sp == ',') {
	    field.end = tmp;
	    tmp = 0;
	    mag = 1;
	  } else if (isdigit(*sp)) {
	    tmp += (*sp -'0') * mag;
	    mag *= 10;
	  } else {
	    fprintf(stderr,
		    "Bad field value "
		    "in argument '%s'\n", *argv);
	    exit(1);
	  }
	field.beg = tmp;
      } else
	switch (*++*argv) {
	case 'n': 
	  break;
	case 'r': 
	  break;
	case 'f': 
	  break;
	case 'd': 
	  break;
	default:
	  fprintf(stderr, "Unrecognized option -%c", **argv);
	}
      push(fields, field);
    }
    printf("beg: %d, end: %d\n", field.beg, field.end);
    printf("all good\n");
  }
