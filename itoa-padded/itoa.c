
#include <stdio.h>
#include <string.h>

/*
 * Exercise 3-6 of The C Programming Language.
 * Version of itoa that outputs a string of length of at least fw,
 * padding it with blanks if necessary.
*/

void reverse(char s[]) {
  int c, i, j;

  for (i = 0, j = strlen(s) - 1; i < j; i++, j--) {
    c = s[i];
    s[i] = s[j];
    s[j] = c;
  }
}

void itoa(int n, char s[], int fw) {
  int i, sign;

  if ((sign = n) < 0)
    n = -n;

  i = 0;
  do {
    s[i++] = n % 10 + '0';
  } while ((n /= 10) > 0);

  for (; i < fw; i++)
    s[i] = ' ';

  if (sign < 0)
    s[i++] = '-';
  s[i] = '\0';
  reverse(s);
}

int main() {
  int n = 111;
  char s[1000];

  itoa(n, s, 3);
  printf("%s\n", s);

  itoa(n, s, 6);
  printf("%s", s);
}
