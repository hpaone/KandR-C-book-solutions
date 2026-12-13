
/*
 * Solution to exercise 1-22 of The C Programming Language (2nd ed.)
 *
 * Wrap inputted lines according to LIMIT. Words that exceed LIMIT are
 * printed whole in the following line.
*/

#include <stdio.h>

#define LIMIT 16
#define MAXLINE 1000
#define TABSTOP 8
#define IN 1
#define OUT 0

int fetchline(char line[], int maxline);

int main() {
  int i, j, c, col, state, len, wordlen;
  char line[MAXLINE];

  state = OUT;
  wordlen = 0;
  while ((len = fetchline(line, MAXLINE)) > 0)
    for (col = i = 0; i < len; ++i) {
      c = line[i];

      if (c == ' ' || c == '\t' || c == '\n')
	state = OUT;
      else
	state = IN;

      if (c == '\n')
	col = 0;
      else if (c == '\t') {
	for (j = 0 ; col > j; j += TABSTOP);
	col = j;
      }

      if (state == IN && c != '\0')
        ++wordlen;
      else {
        if (col > LIMIT) {
	  printf("\n");
	  col = 0;
	}

        for (j = i - wordlen; j <= i; ++j, ++col)
	  printf("%c", line[j]);
	wordlen = 0;
      }
    }
}

int fetchline(char s[], int lim) {
  int c, i;

  for (i = 0; i < lim - 1 && (c = getchar()) != EOF && c != '\n'; ++i)
    s[i] = c;

  if (c == '\n') {
    s[i] = c;
    ++i;
  }

  s[i] = '\0';
  return i;
}
