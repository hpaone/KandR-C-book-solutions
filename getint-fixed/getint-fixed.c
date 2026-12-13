
/*
 * Exercise 5-1 of The C Programming Language.
 * Fix the getint implementation provided by the book so that a lone
 * '+' or '-' doesn't output a zero.
*/

#include <stdio.h>
#include <ctype.h>

#define SIZE 100

#define ungetch(c) handlech(1, c)
#define getch() handlech(0, 0)

int getint(int *);
int handlech(int, char);

int main() {
  int n, array[SIZE];

  for (n = 0; n < SIZE && getint(&array[n]) != EOF; n++)
    ;
}

int getint(int *pn) {
  int c, sign;

  while (isspace(c = getch()))
    ;
  if (!isdigit(c) && c != EOF && c != '+' && c != '-') {
    ungetch(c);
    return 0;
  }
  sign = (c == '-') ? -1 : 1;
  if ((c == '+' || c == '-') && !isdigit((c = getch()))) {
    ungetch(c);
    return 0;
  }
  for (*pn = 0; isdigit(c); c = getch())
    *pn = 10 * *pn + (c - '0');
  *pn *= sign;
  if (c != EOF)
    ungetch(c);
  printf("%d\n", *pn);
  return c;
}

int handlech(int pushback, char c) {
  int tmp;
  static int buf = EOF;

  if (pushback) {
    buf = c;
    return 0;
  }
  if (buf != EOF) {
    tmp = buf;
    buf = EOF;
    return tmp;
  }
  return getchar();
}
