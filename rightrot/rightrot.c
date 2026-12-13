
#include <stdio.h>

/*
 * Exercise 2-8 of The C Programming Language.
 * Rotates the bits in X n times, that is, it shifts the bit sequence
 * to the right n times and any number that would be lost, loops back
 * around to the beginning. For example 9 shifted twice:
 *
 * 1001 -> 1100 -> 0110
 *
 * Yields 6.
*/

int rightrot(int x, int n) {
  int i, mask;

  for (i = 0; i < n; ++i) {
    mask = x & ~(~0U << 1);
    x >>= 1; 
    if (mask > 0)
      x = (x | mask << 1) << 1; 
  }
  return x;
}

int main() {
  printf("%d", rightrot(9, 2));
}
