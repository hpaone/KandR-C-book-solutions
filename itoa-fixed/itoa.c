
#include <stdio.h>
#include <string.h>
#include <limits.h>


/*
 * Exercise 3-4 of The C Programming Language.
 * Make itoa handle converting INT_MIN (i.e., the largest negative
 * integer supported by the system) to a string.
 *
 * Explanation
 * In a two-complement number system, we have space for an extra
 * number, unlike in the one-complement system which has two
 * representations for 0. So, assuming an 8 bit number, we can
 * represent integers from -128 to 127. Notice that we have an extra
 * negative number here. This makes the original conversion approach
 * of making n positive and adding the sign later not work in the
 * specific case of INT_MIN (-128 in our example), because the
 * conversion, n = -(-128) = 128, would cause n to overflow (since the
 * its maximum value is 127).
*/

void reverse(char s[]) {
  int c, i, j;

  for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
    c = s[i];
    s[i] = s[j];
    s[j] = c;
  }
}

void itoa(int n, char s[]) {
  int i, sign, incr;

  incr = 0;

  if ((sign = n) < 0) {
    if (n == INT_MIN) {
      n++;
      incr = 1;
    }
    n = -n;
  }

  i = 0;
  do {
    s[i] = n % 10 + '0';
    if (incr) {
      s[i] += 1;
      incr = 0;
    }
    i++;
  } while ((n /= 10) > 0);
  if (sign < 0)
    s[i++] = '-';
  s[i] = '\0';
  reverse(s);
}

int main() {
  char s[1000];

  itoa(INT_MIN, s);
  printf("INT_MIN as an integer: %d\n", INT_MIN);
  printf("INT_MIN converted to a string: %s", s);
}
