
#include <stdio.h>
#include <string.h>

/*
 * Exercise 3-3 of The C Programming Language.
 * Copy the string s1 to s2 while expanding notations such as "a-z",
 * "A-Z" and "0-9" to the characters in their respective ranges.
 * 
 * The implementation relies on the ASCII encoding for expanding the
 * shorthand notation. This has the side-effect that ranges that
 * apparently shouldn't work (e.g. "!-&") are perfectly valid.
*/

int expand(char s1[], char s2[], int s2max) {
  int i, j, expanded, s1max;
  char lower, upper;

  expanded = lower = upper = 0;
  s1max = strlen(s1);
  for (i = j = 0; i < s1max; i++, j++)
    if (j > s2max)
      return -1;
    else if (s1[i] == '-' && i - 1 >= 0
	     && i + 1 < s1max && !expanded) {
      lower = s1[i - 1];
      upper = s1[i + 1];

      if (lower == '-' || upper == '-')
	s2[j] = '-';
      else if (lower != ' ' && upper != ' ') {
	lower++;
	for (; lower <= upper; lower++, j++) {
	  if (j > s2max)
	    return -1;
	  s2[j] = lower;
	}
        j--; // avoid incrementing j twice
	i++;
	expanded = 1;
      }
    } else {
      s2[j] = s1[i];
      expanded = 0;
    }

  return 0;
}

int main() {
  int s2max = 1000;
  char s1[] = "Alphabet: a-zA-Z\nNumbers: 0-9-3-8\nOther: --a-k-3-9--";
  char s2[s2max];
  if (expand(s1, s2, s2max) < 0)
    printf("Failed to copy whole string.\n");
  printf("%s\n", s2);
}
