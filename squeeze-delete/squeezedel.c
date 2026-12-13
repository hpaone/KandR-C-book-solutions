
#include <stdio.h>


/*
 * Exercise 2-4 of The C Programming Language.
 * Assuming two strings s1 and s2, remove all characters from s1 that
 * are present in s2.
*/

void squeeze(char s1[], char s2[]) {
  int i, j, k, c;

  for (i = 0; s2[i] != '\0'; ++i)
    for (j = 0; s1[j] != '\0'; ++j)
      if (s2[i] == s1[j]) {
        for (c = j, k = c + 1; (s1[c++] = s1[k++]) != '\0';)
	  ;
      }
}

int main() {
  char s1[] = "A test string";
  char s2[] = "test";
  squeeze(s1, s2);
  printf("%s", s1);
}
