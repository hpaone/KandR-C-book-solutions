
/*
 * Exercise 5-2 of The C Programming Language.
 * Implementation of getfloat, which should still return a integer
 * value since, like its getint sibling, it returns chars and,
 * possibly, EOF; only it's argument, a pointer to the array element,
 * should be a double.
*/

#include <stdio.h>
#include <ctype.h>

#define SIZE 100

#define ungetch(c) handlech(1, c)
#define getch() handlech(0, 0)

int getfloat(double *);
int handlech(int, char);

int main() {
  int n;
  double array[SIZE];

  for (n = 0; n < SIZE && getfloat(&array[n]) != EOF; n++)
    ;
}

int getfloat(double *pn) {
  int c, sign;
  double decimal;

  while (isspace(c = getch()))
    ;
  if (!isdigit(c) && c != EOF
      && c != '+' && c != '-' && c != '.') {
    ungetch(c);
    return 0;
  }
  sign = (c == '-') ? -1 : 1;
  if ((c == '+' || c == '-') &&
      !isdigit((c = getch()))) {
    ungetch(c);
    return 0;
  }
  for (*pn = 0; isdigit(c); c = getch())
    *pn = 10 * *pn + (c - '0');

  if (c == '.' && isdigit(c = getch()))
    for (decimal = 10; isdigit(c); c = getch(), decimal *= 10)
      *pn += (c - '0') / decimal;
  else
    ungetch(c);

  *pn *= sign;
  if (c != EOF)
    ungetch(c);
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
