
#include <stdio.h>

/*
 * Exercise 4-12 of The C Programming Language.
 * Recursive version of itoa. Note the need of counting the function
 * invocations to properly reset the index counter and to add the null
 * terminator.
*/

#define MAXSIZE 100

int itoa(int, char []);

int main() {
  int n;
  char s[MAXSIZE];

  n = 17539;
  itoa(n, s);
  printf("%d -> '%s'\n", n, s);

  n = 100;
  itoa(n, s);
  printf("%d -> '%s'\n", n, s);
}

int itoa(int n, char s[]) {
  int tmp;
  static int i = 0;
  static int stack = 0;

  if (i > MAXSIZE) {
    i = 0;
    return -1;
  }

  tmp = n;
  if ((n /= 10) > 0) {
    stack++;
    itoa(n, s);
  }
  s[i++] = tmp % 10 + '0';

  if (--stack < 0) {
    s[i] = '\0';
    i = stack = 0;
  }
  return 0;
}
