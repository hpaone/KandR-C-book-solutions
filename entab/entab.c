
/*
 * Exercise 1-21 of The C Programming Language.
 * Replace strings of blanks with a combination of tabs and blanks.
*/

#include <stdio.h>

#define TABSTOP 8

int main() {
  int i, c, tabs, blanks, col;

  for (blanks = col = 0; (c = getchar()) != EOF; ++col) {
    if (c == ' ') {
      while (c == ' ' && (c = getchar()) != EOF)
	++blanks;

      tabs = (blanks + col) / TABSTOP;

      for (i = 0; i < tabs; ++i)
        printf("\t");

      if (tabs > 0)
	blanks = col + blanks - TABSTOP * tabs;

      for (i = 0; i < blanks; ++i)
	printf(" ");

      blanks = 0;
    } else if (c == '\n')
      col = -1;
    printf("%c", c);
  }
}
