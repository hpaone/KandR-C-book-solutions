
#include <stdio.h>

/*
 * Exercise 2-9 of The C Programming Language.
 * Count the 1 bits in x.
*/

int bitcount(unsigned x) {
  int b;

  for (b = 0; x; x &= (x - 1), b++)
    ;
  return b;
}

int main() {
  printf("%d", bitcount(3U));
}
