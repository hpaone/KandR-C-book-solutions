
#include <stdlib.h>
#include <stdio.h>
#include <stdarg.h>

#include "libextra.h"

void swap(void *a, void *b)
{
  void **_a = a;
  void **_b = b;

  void **c = malloc(sizeof(a));
  *c = *_a;
  *_a = *_b;
  *_b = *c;
  free(c);
}

void swap_el(void *a[], int i, int j)
{
  void *tmp = a[i];
  a[i] = a[j];
  a[j] = tmp;
}

void reverse_array(void *i[], size_t size)
{
  void **j = i + size - 1;
  size = size / 2;
  while (i < j)
    swap(i++, j--);
}

void _hoare_qsort(void *v[],
		  int (*cmp)(void *, void *),
		  int lo, int hi)
{
  if (lo >= hi) return;

  // This is a slight optimization; we do a simple swap when only two
  // elements are present
  if (lo == hi - 1) {
    if (cmp(v[lo], v[hi]) >= 0)
      swap_el(v, lo, hi);
    return;
  }

  int l = lo;
  int r = hi + 1;
  while (1) {
    while (l < hi && cmp(v[lo], v[++l]) >= 0)
      ;
    while (r > lo && cmp(v[lo], v[--r]) <= 0)
      ;
    if (l >= r) break;
    swap_el(v, r, l);
  }
  swap_el(v, lo, r);

  _hoare_qsort(v, cmp, lo, r);
  _hoare_qsort(v, cmp, l, hi);
}

void _lomuto_qsort(void *v[],
		   int (*cmp)(void *, void *),
		   int lo, int hi)
{
  if (lo >= hi) return;

  int last = lo;
  int i = lo - 1;
  while (++i < hi) {
    if (cmp(v[i], v[hi]) <= 0)
      swap_el(v, i, last++);
  }
  swap_el(v, last, hi);
  _lomuto_qsort(v, cmp, 0, last - 1);
  _lomuto_qsort(v, cmp, last + 1, hi);
}
