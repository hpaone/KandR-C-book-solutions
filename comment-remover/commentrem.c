
#include <stdio.h>

/*
 * Exercise 1-23 of The C Programming Language.
 * Removes C comments from code.
*/

int main() {
  int c, lastc, instr, incomment, print_slash;

  incomment = print_slash = lastc = instr = 0;
  for (; (c = getchar()) != EOF; lastc = c) {
    if (c == '"' && !incomment)
      instr = instr ? 0 : 1;

    if (!instr) {
      if (lastc == '/') {
	if (c == '/' && !incomment) {
	  while ((c = getchar()) != EOF && c != '\n')
	    ;
	  continue; 
	} else if (c == '*')
	  incomment = 1;
      } else if (lastc == '*' && c == '/') {
	incomment = 0;
      } else if (lastc == '/' && c != '/' && c != '*')
	printf("/");
    }

    if (!incomment && c != '/')
      printf("%c", c);

    if (instr && c == '/')
      printf("/");
  }
}
