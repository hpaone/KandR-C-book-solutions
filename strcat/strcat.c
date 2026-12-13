
/*
 * Exercise 5-3 of The C Programming Language.
 * Implementation of strcat(s, t) (appends a string s to the end of t)
 * with pointers.
*/

#include <stdio.h>

void mystrcat(char *, char *);

int main() {
  char s[1000] = "Hello";
  char *t;

  t = ", world!";
  mystrcat(s, t);
  printf("%s", s);
}

void mystrcat(char *s, char *t) {
  while (*++s)
    ;
  while ((*s++ = *t++))
    ;
}
