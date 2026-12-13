
/*
 * Exercise 1-21 of The C Programming Language.
 * Replace \t characters for TABSTOP amount of spaces.
*/

#include <stdio.h>

#define TABSTOP 4

int main() {
  int c, i;

  while ((c = getchar()) != EOF)
    if (c == '\\') {
      if ((c = getchar()) == 't')
	for (i = 0; i < TABSTOP; ++i)
	  printf(" ");
      else if (c == EOF)
        break;
      else
	printf("\\%c", c);
    } else
      printf("%c", c);
}
