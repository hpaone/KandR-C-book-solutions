
#include <stdio.h>

/*
 * Exercise 1-24 of The C Programming Language.
 * Does syntax checking for characters that are balanced. Takes
 * comments in consideration.
*/

int main() {
  struct In {
    int parentheses;
    int doubleq;
    int singleq;
    int brackets;
    int braces;
    int singlecom;
    int multicom;
  };

  int i, c, lastc, escapedbackslash, structlen;
  struct In in = {0};
  structlen = 5;

  escapedbackslash = lastc = 0;
  for (; (c = getchar()) != EOF; lastc = c) {
    if (lastc == '\\' && c == '\\' && !(in.multicom || in.singlecom)) {
      if (!(in.doubleq || in.singleq))
        printf("Found backslash outside double or single quotes.\n");
      else {
        escapedbackslash = 1;
	continue;
      }
    }

    if (lastc != '\\' && !escapedbackslash && !(in.multicom || in.singlecom)) {
      if (c == '"' && !in.singleq)
	in.doubleq = !in.doubleq;
      else if (c == '\'' && !in.doubleq)
	in.singleq = !in.singleq;
    }

    if (lastc == '/') {
      if (c == '/' && !in.multicom)
        in.singlecom = 1;
      else if (c == '*')
        in.multicom = 1;
    }

    if (in.singlecom && c == '\n')
      in.singlecom = 0;
    else if (lastc == '*' && c == '/' && !(in.singleq || in.doubleq))
      in.multicom = 0;

    if (!(in.doubleq || in.singleq || in.singlecom || in.multicom)) {
      if (c == '(')
	++in.parentheses;
      else if (c == ')') {
	if (in.parentheses <= 0)
          printf("Found closing parentheses without opening pair.\n");
	else
	  --in.parentheses;
      } else if (c == '[')
	in.brackets = 1;
      else if (c == ']') {
	if (!in.brackets)
	  printf("Found closing brackets without opening pair.\n");
	in.brackets = 0;
      } else if (c == '{') {
        if (in.brackets)
          printf("Found braces inside brackets.\n");
	++in.braces;
      } else if (c == '}') {
        if (in.braces <= 0)
          printf("Found closing braces without opening pair.\n");
        else
	  --in.braces;
      }
    }

    escapedbackslash = 0;
  }

  if (in.doubleq)
    printf("Found non-closed double quotes.\n");
  if (in.singleq)
    printf("Found non-closed singles quotes.\n");
  if (in.parentheses > 0)
    printf("Found non-closed parentheses.\n");
  if (in.braces)
    printf("Found non-closed braces.\n");
  if (in.brackets)
    printf("Found non-closed brackets.\n");
  if (in.multicom)
    printf("Found non-closed multi-line comment.\n");
}
