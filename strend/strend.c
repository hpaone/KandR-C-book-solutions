
/*
 * Exercise 5-4 of The C Programming Language.
 * Implementation of strend(s, t), which checks if t occurs in the end
 * of s.
*/

#include <stdio.h>

int strend(char *, char *);

int main() {
  char *s, *t, *u;

  s = "Hello, world!";
  t = "world!";
  u = "word!";
  printf("The string '%s' %s in %s\n",
         t, (strend(s, t)) ? "occurs" : "doesn't occur", s);
  printf("The string '%s' %s in %s",
         u, (strend(s, u)) ? "occurs" : "doesn't occur", s);
}

int strend(char *s, char *t) {
  while (*++s)
    ;
  while (*++t)
    ;
  while (*--t)
    if (*t != *--s)
      return 0;
  return 1;
}
