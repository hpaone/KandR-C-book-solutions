
/* K&R Exercise 5-13 --- Tail implementation

   This is a (very) simple implementation of the tail command, as
   required by the exercise.  Unlike what's required, I doesn't use
   allocate memory how its specified, since I feel that has little
   real world application.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NLINES 10

void die(char *msg) {
  printf("%s\n", msg);
  exit(1);
}

int main(int argc, char **argv)
{
  int nlines = NLINES;
  char *cerr[1];

  // Argument parsing
  while (--argc > 0 && *argv++) {
    if (strcmp(*argv, "-n")) {
      if (--argc < 0) die("tail: missing argument for option '-n'\n");
      nlines = strtol(*argv, cerr, 10);
      if (**cerr != 0)
	die("tail: -n should be a number");
      break;
    }
  }
  if (nlines <= 0)
    die("tail: -n should be a positive integer");

  // Output nlines read from STDIN
  char c;
  int count = 0;
  while ((c = fgetc(stdin)) != EOF) {
    if (c == '\n' && ++count == nlines) {
      printf("\n");
      break;
    }
    printf("%c", c);
  }

  return 0;
}
