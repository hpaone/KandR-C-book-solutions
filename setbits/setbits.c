
#include <stdio.h>

/*
 * Exercise 2-6 of The C Programming Language.
 * Sets the bits of x starting at position p to the n first bits of y.
*/

int setbits(int x, int p, int n, int y) {
  return x & ~(~(~0U << n) << p) | (y & ~(~0U << n)) << p;
}

int main() {
  printf("%d", setbits(19, 0, 3, 12));
}
