#ifndef LIBETXRA_H
#define LIBETXRA_H

#define DIE(fmt, args...)			\
  {						\
    fprintf(stderr, fmt, ##args);		\
    exit(1);					\
  }						\

#define HOARE_QSORT(v, size, cmp)		\
  _hoare_qsort(v, cmp, 0, size - 1)		\

#define LOMUTO_QSORT(v, size, cmp)		\
  _lomuto_qsort(v, cmp, 0, size - 1)		\

void swap(void *, void *);
void swap_el(void *[], int, int);
void reverse_array(void *[], size_t);
void print_strings(char **);
void _hoare_qsort(void *[],
		  int (*f)(void *, void*),
		   int, int);
void _lomuto_qsort(void *[],
		   int (*f)(void *, void*),
		    int, int);

#endif
