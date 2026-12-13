
#include <stdio.h>
#include <string.h>
#include <limits.h>

/*
 * Exercise 3-5 of The C Programming Language.
 * Convert n to base b representation and copy it to char array s. Has
 * specific notation for base 16 (HEX) notation.
 *
 * On handling negative numbers
 * In two-complement systems, To convert negative numbers that aren't
 * in bases other than 10 using our methodology of parsing the number
 * backwards and then reversing it, we need to use its complement,
 * which can be found by applying the formula:
 *
 * negative_representation = 2^(bit_amount) - positive_representation
 *
 * Example usage for -6:
 *
 * 2^4 - 110 (6) = 1010 (-6 or unsigned 10)
*/

int powbase2(int exponent) {
  int i, res;

  res = 1;
  for (i = 0; i < exponent; i++)
    res *= 2;
  return res;
}

void reverse(char s[]) {
  int c, i, j;

  for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
    c = s[i];
    s[i] = s[j];
    s[j] = c;
  }
}

int bitcount(int x) {
  int b;

  for (b = 0; x; x >>= 1, b++)
    ;
  return b;
}

void itob(int n, char s[], int b) {
  int i, sign, incr;

  incr = 0;

  if ((sign = n) < 0) {
    if (n == INT_MIN) {
      n++;
      incr = 1;
    }

    if (b == 10)
      n = -n;
    else 
      n = powbase2(bitcount(-n) + 1) - -n;
  }

  i = 0;
  do {
    s[i] = n % b + '0';

    if (b == 16 && s[i] >= '9')
      s[i] += 7;

    if (incr) {
      s[i] += 1;
      incr = 0;
    }

    i++;
  } while ((n /= b) > 0);

  if (sign < 0 && b == 10)
    s[i++] = '-';
  else if (b == 16) {
    s[i++] = 'x';
    s[i++] = '0';
  }

  s[i] = '\0';
  reverse(s);
}

int main() {
  int n;
  char s[1000];

  n = -20;
  itob(n, s, 10);
  printf("Decimal: %d -> %s\n", n, s);

  n = 6;
  itob(n, s, 2);
  printf("Binary: %d -> %s\n", n, s);

  n = -6;
  itob(n, s, 2);
  printf("Binary: %d -> %s\n", n, s);

  n = 10;
  itob(n, s, 16);
  printf("Hex: %d -> %s\n", n, s);

  n = -6;
  itob(n, s, 16);
  printf("Hex: %d -> %s\n", n, s);

  n = 163;
  itob(n, s, 16);
  printf("Hex: %d -> %s\n", n, s);
}
