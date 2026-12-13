
#include <stdio.h>

/*
 * Exercise 3-2 of The C Programming Language.
 * Copy t to s while transforming escape sequences into their textual
 * counterparts. Also do the inverse the operation.
*/

int unescape(char s[], char t[]) {
  int i, j, max, backslash;

  for (max = 0; s[max] != '\0'; ++max)
    ;

  --max;
  backslash = 0;
  for (i = j = 0; t[i] != '\0'; ++i, ++j) {
    if (j > max)
      return -1;

    if (t[i] == '\\')
      backslash = 1;

    if (backslash) {
      switch (t[i]) {
      case 'a':
	s[j] = '\a';
	break;
      case 'b':
	s[j] = '\b';
	break;
      case 't':
	s[j] = '\t';
	break;
      case 'n':
	s[j] = '\n';
	break;
      case 'v':
	s[j] = '\v';
	break;
      case 'f':
	s[j] = '\f';
	break;
      case 'r':
	s[j] = '\r';
	break;
      }
      backslash = 0;
    } else
      s[j] = t[i];
  }
  return 1;
}

int escape(char s[], char t[]) {
  int i, j, max;

  for (max = 0; s[max] != '\0'; ++max)
    ;

  --max;
  for (i = j = 0; t[i] != '\0'; ++i, ++j) {
    if (j > max)
      return -1;

    if (t[i] <= 31) {
      s[j] = '\\';
      ++j;
    }

    switch (t[i]) {
    case '\a':
      s[j] = 'a';
      break;
    case '\b':
      s[j] = 'b';
      break;
    case '\t':
      s[j] = 't';
      break;
    case '\n':
      s[j] = 'n';
      break;
    case '\v':
      s[j] = 'v';
      break;
    case '\f':
      s[j] = 'f';
      break;
    case '\r':
      s[j] = 'r';
      break;
    default:
      s[j] = t[i];
      break;
    }
  }
  return 1;
}

int main() {
  char s[] = "---------------------------------------";
  char t[] = "A tab\tThan a newline\nMore text here";
  printf("%s\n",
         (escape(s, t) < 0) ? "Failed to copy full string" : "Copied successfully");
  printf("%s\n\n", s);

  char s1[] = "---------------------------------------";
  printf("%s\n",
         (unescape(s1, t) < 0) ? "Failed to copy full string" : "Copied successfully");
  printf("%s", s1);
}
