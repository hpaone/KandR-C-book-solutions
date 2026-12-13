
/*
 * Exercise 2-3 of The C Programming Language.
 * Naively converts a string representing a hex number into a
 * integer. Assumes a ASCII encoding.
*/

#include <stdio.h>

int htoi(char hexstr[]);

int main() {
  printf("%d", htoi("0xACA"));
}

int htoi(char h[]) {
  int i, n, c;

  n = 0;
  for (i = 0; h[i] != '\0'; ++i) {
    c = h[i];
    n *= 16;

    if (c == 'x' || c == 'X')
      continue;
    else if (c < '0' || c > '9' && c < 65
	     || c > 70 && c < 97 || c > 102)
      return -1;
    else if (c >= 65 && c <= 70)
      c -= 55;
    else if (c >= 97 && c <= 102)
      c -= 87;
    else
      c = c - '0';

    n += c;
  }
  return n;
}
