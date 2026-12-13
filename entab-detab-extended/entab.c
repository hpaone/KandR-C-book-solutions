
/*
 * Exercise 5-11 of The C Programming Language.
 * Make entab accept a list of tab-stops.
 */

#include <stdio.h>
#include <ctype.h>

#define TABSTOP 8
#define MAXLINE 1000
#define MAXLIST 1000

int fetchline(char *, int);
int filltabwidth(int col, int tabstop);

int main(int argc, char* argv[]) {
  int n, ti, i, j, col, tabstop;
  int tabs[MAXLIST];
  char s[MAXLINE];

  ti = 0;
  while (--argc && argv++) {
    for (; **argv; (*argv)++) {
      while (**argv == ' ' && **argv == '\t' && *++*argv)
	;
      for (n = 0; isdigit(**argv); (*argv)++)
	n = n * 10 + **argv - '0';

      if (n > 0)
	tabs[ti++] = n;

      if (**argv == '\0')
	break;
      else if (**argv != ',') {
	printf("entab: unexpected character '%c'", **argv);
	return 1;
      } else if (i > MAXLIST) {
	printf("entab: max amount of tab-stops exceeded.");
	return 1;
      }
    }
  }

  while (fetchline(s, MAXLINE)) {
    for (col = j = i = 0; s[i]; i++) {
      if (s[i] == '\t') {
	tabstop = (j == ti) ? TABSTOP : tabs[j++];
	col = filltabwidth(col, tabstop);
	continue;
      }
      printf("%c", s[i]);
      col++;
    }
  }
}

int filltabwidth(int col, int tabstop) {
  int lastcol;

  for (lastcol = 0; lastcol < col + 1; lastcol += tabstop)
    ;
  for (; col < lastcol - 1; col++)
    printf(" ");
  return lastcol - 1;
}

int fetchline(char s[], int max) {
  int i, c;

  i = 0;
  while ((c = getchar()) != '\n') {
    if (i == max) {
      s[i - 1] = '\0';
      return 0;
    }

    if (c == EOF) {
      s[i] = '\0';
      return 0;
    }
    s[i++] = c;
  }

  if (i == max)
    i--;
  else if (c == '\n')
    s[i++] = '\n';

  s[i] = '\0';
  return 1;
}
