
/*
 * Exercise 5-5 of The C Programming Language.
 * Implement versions of strcpy, strcat and strcmp that take an extra
 * argument, n, that indicates the amount of chars to operate on.
*/

#include <stdio.h>

void nstrcpy(char *, char *, int);
void nstrcat(char *, char *, int);
int nstrcmp(char *, char *, int);

int main() {
  char s[1000] = "Hello, World!";
  char *t, *u, *v;
  int n;

  t = "Hello, beautiful world!";
  n = 16;
  nstrcpy(s, t, n);
  printf("strcpy: %s\n", s);

  u = " world of mine!";
  n = 6;
  nstrcat(s, u, n);
  printf("strcat: %s\n", s);

  v = "Hello!";
  n = 5;
  printf("nstrcmp: %d\n", nstrcmp(s, v, n));
}

void nstrcpy(char *s, char *t, int n) {
  int i;

  i = 1;
  while ((*s++ = *t++))
    if (i++ == n)
      break;
}

void nstrcat(char *s, char *t, int n) {
  int i;

  while (*++s)
    ;

  i = 1;
  while ((*s++ = *t++))
    if (i++ == n)
      break;
}

int nstrcmp(char *s, char *t, int n) {
  int i;

  i = 1;
  for (; *s == *t; s++, t++, i++)
    if (*s == '\0' || i == n)
      return 0;
  return *s - *t;
}
