
#include <stdio.h>

/*
 * Exercise 2-7 of The C Programming Language.
 * Starting at p (0 indexed), negate the first n bits of x.
*/

int invert(int x, int p, int n) {
  return x & ~(~(~0U << n) << p);
}

int main() {
  printf("%d", invert(15, 1, 2));
}
