
/*
 * Exercise 5-10 of The C Programming Language.
 * Implementation of expr, which evaluates a reverse Polish ex from
 * the command line. Remember to escape the star (*) character when
 * using it from the command line.
*/

#include <stdio.h>
#include <ctype.h>

#define STACKSIZE 1000

int main(int argc, char *argv[]) {
  double left, right, n, p;
  double stack[STACKSIZE];
  int sign, action, i;
  char c;

  i = 0;
  while (--argc && ++argv) {
    p = 10;
    n = sign = 0;
    if (isdigit(**argv) ||
        (**argv == '-' || **argv == '+') && isdigit(*(*argv + 1))) {
      if (**argv == '-' && isdigit(*++(*argv)))
	sign = 1;
      while (isdigit(c = *(*argv)++))
	n = n * p + c - '0';
      if (c == '.')
	for (c = **argv; isdigit(c); p *= 10, c = *++(*argv))
	  n += (c -'0') / p;
      stack[i++] = (sign) ? -n : n;
      continue;
    }
    if (i < 2) {
      printf("expr: equation is invalid.");
      return 1;
    }
    right = stack[--i];
    left = stack[--i];
    switch (**argv) {
    case '+':
      stack[i++] = left + right;
      break;
    case '-':
      stack[i++] = left - right;
      break;
    case '*':
      stack[i++] = left * right;
      break;
    case '/':
      if (right == 0) {
	printf("expr: Invalid division by 0 detected.\n");
	return 1;
      }
      stack[i++] = left / right;
      break;
    default:
      break;
    }
  }
  printf("%.8g\n", stack[0]);
  if (i > 1) {
    printf("expr: leftover arguments in command-line.\n");
    return 1;
  }
}
