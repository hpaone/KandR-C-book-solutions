
/*
 * Exercise 5-6 of The C Programming Language.
 * Implementations, using pointers, of some of the previous functions
 * previously presented on the book.
*/

#include <stdio.h>

int mygetline(char*, int);
void reverse(char*);
int atoi(char*);
void itoa(int, char*);
int strindex(char*, char*);

#define MAXSIZE 1000

int main() {
  int len;
  char l[MAXSIZE];
  len = mygetline(l, MAXSIZE);
  printf("mygetline:\nlength = %d\nOutput: %s", len, l);

  char rev[] = "Hello, world!";
  reverse(rev);
  printf("reverse: %s\n", rev);

  char *n = "-42069";
  int num = atoi(n);
  printf("atoi: '%s' -> %d\n", n, num);

  char s[MAXSIZE];
  itoa(num, s);
  printf("itoa: %d -> '%s'\n", num, s);

  char *haystack = "Take nothing for granted.";
  char *needle = "for";
  int i = strindex(haystack, needle);
  printf("strindex: %d\n", i);
}

int mygetline(char *to, int max) {
  int i;
  char c;

  for (i = 0; i < max - 1 && (c = getchar()) != EOF && c != '\n'; i++, to++)
    *to = c;
  if (c == '\n') {
    *to = c;
    to++;
    i++;
  }
  *to = '\0';
  return i;
}

void reverse(char *s) {
  char c;
  char *p;

  p = s;
  while (*++p)
    ;
  for (p--; p > s; s++, p--) {
    c = *s;
    *s = *p;
    *p = c;
  }
}

int atoi(char *s) {
  int n, p, sign;

  sign = 1;
  if (*s++ == '-')
    sign = -1;

  for (n = 0, p = 10; *s;ls++)
    n = n * p + (*s - '0');
  return n * sign;
}

void itoa(int n, char *s) {
  char *p;
  int sign;

  sign = 0;
  if (n < 0) {
    sign = 1;
    n *= -1;
  }

  p = s;
  for (; n > 0; n /= 10)
    *s++ = n % 10 + '0';
  if (sign)
    *s++ = '-';
  *s = '\0';
  reverse(p);
}

int strindex(char *s, char *t) {
  int i, j;
  char *ps, *pt;

  for (i = j = 0, pt = t; *s; s++, i++, j = 0, t = pt) {
    for (ps = s; *s && *t && *s == *t; s++, t++)
      j = 1;
    if (j && *t == '\0')
      return i; 
    s = ps;
  }
  return -1;
}
