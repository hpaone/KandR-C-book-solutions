
#include <stdio.h>

/*
 * Exercise 4-1 of The C Programming Language.
 * Returns the rightmost index of string s where t wholly matches one
 * of its sub-strings.
*/

int strindex(char s[], char t[]) {
  int i, j, k, lastmatchidx;

  lastmatchidx = 0;
  for (i = 0; s[i] != '\0'; i++) {
    for (j = i, k = 0; t[k] != '\0' && s[j] == t[k]; j++, k++)
      ;
    if (k > 0 && t[k] == '\0')
      lastmatchidx = i;
  }
  return lastmatchidx ? lastmatchidx : -1;
}

int main() {
  char s[] = "Hello! This is test string meant for testing.";
  char t[] = "test";

  printf("%d", strindex(s, t));
}
