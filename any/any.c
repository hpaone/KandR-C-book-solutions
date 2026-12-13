
#include <stdio.h>

/*
 * Exercise 2-5 of The C Programming Language.
 * Assuming two strings s1 and s2, return the index of s1 where the
 * first match between s2 and s1 is found.
*/

int any(char s1[], char s2[]) {
  int i, j;

  for (i = 0; s1[i] != '\0'; ++i)
    for (j = 0; s2[j] != '\0'; ++j)
      if (s1[i] == s2[j])
	return i;
  return -1;
}

int main() {
  printf("Index: %d", any("Test string", "ing"));
}
