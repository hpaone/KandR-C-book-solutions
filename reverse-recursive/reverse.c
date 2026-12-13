
#include <stdio.h>

/*
 * Exercise 4-13 of The C Programming Language.
 * Recursive version of reverse(s).
*/

void reverse(char[]);

int main() {
  char s[] = "This is a test string";
  printf("Original: %s\n", s);
  reverse(s);
  printf("Reversed: %s\n", s);
}

void reverse(char s[]) {
  char c;
  static int i = 0;
  static int j = 0;

  c = s[i];

  if (s[++i] != '\0') {
    j++;
    reverse(s);
  }

  if (--i < 0) {
    i = j = 0;
    return;
  }

  s[j - i] = c;
}
