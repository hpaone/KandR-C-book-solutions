
/*
 * Exercise 4-3 of The C Programming Language.
 * Add the modulus operator and support for negative number to
 * initially provided code for the calculator.

 * Exercise 4-4 of The C Programming Language.
 * Add commands for printing, duplicating, clearing the stack and for
 * swapping its top two elements.

 * Exercise 4-5 of The C Programming Language.
 * Add support for commands from the math.h library (e.g. sin, exp,
 * pow, etc). Only a few were added, since this a somewhat tedious work.

 * Exercise 4-6 of The C Programming Language.
 * Add support for variables, with names ranging from a-z, and to a
 * variable containing the most recently printed value.

 * Exercise 4-7 of The C Programming Language.
 * Add the ungets function for pushing a whole string back into the
 * buffer. It only really needs to interface with ungetch, since ungets
 * just a loop on this function.

 * Exercise 4-8 of The C Programming Language.
 * Rewrite getch and ungetch to assume only one character of
 * push back. The previous implementation as extracted from the C
 * Programming Language was kept as comments.

 * Exercise 4-9 of The C Programming Language.
 * Handle EOF push back. I opted for the simplest approach: just
 * ignore it and output an error.

 * Exercise 4-11 of The C Programming Language.
 * Modify getopt to make it needless to use ungetch. This
 * implementation relies on using a static variable to act as one char
 * buffer; it also makes it unnecessary to use getch. The altered
 * function was named getop_static_var.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

#define MAXOP 100
#define NUMBER '0'
#define MAXVAL 100
#define BUFSIZE 100
#define MAXVARS 26

// From the original implementation in the book
//char buf[BUFSIZE];
//int bufp = 0;

char buf = EOF;
int sp = 0;
double val[MAXVAL];

double modulo(double, double);
int getop(char []);
int getop_static_var(char []);
int getch(void);
void ungetch(int);
void ungets(char []);
double pop(void);
void push(double);
void show();
void dup(void);
void swap(void);
void clear(void);

int main() {
  int i, type, nop;
  double op2, recent;
  double vars[MAXVARS];
  char v;
  char s[MAXOP];

  for (i = 0; i < MAXVARS; i++)
    vars[i] = 0;

  recent = nop = 0;
  v = '\0';

  while ((type = getop_static_var(s)) != EOF) {
    if (type >= 97 && type <= 120)
      push(vars[type -  97]);

    switch (type) {
    case NUMBER:
      push(atof(s));
      break;
    case '+':
      push(pop() + pop());
      break;
    case '*':
      push(pop() * pop());
      break;
    case '-':
      op2 = pop();
      push(pop() - op2);
      break;
    case '/':
      op2 = pop();
      if (op2 != 0.0)
	push(pop() / op2);
      else
	printf("Error: division by zero!\n");
      break;
    case '%':
      push(modulo(pop(), pop()));
      break;
    case '=':
      vars[v - 97] = pop();
      v = '\0';
      nop = 1;
      break;
    case '\\':
      push(cos(pop()));
      break;
    case '~':
      push(sin(pop()));
      break;
    case '&':
      push(exp(pop()));
      break;
    case '^':
      push(pow(pop(), pop()));
      break;
    case 'R':
      printf("Recent: %.8g\n", recent);
      nop = 1;
      break;
    case 'P':
      show();
      for (i = 0; i < MAXVARS; i++) {
	printf("%c = %.8g%s", i + 97, vars[i],
               (i == MAXVARS - 1) ? "\n" : ", ");
	if ((i + 1) % 4 == 0)
	  printf("\n");
      }
      nop = 1;
      break;
    case 'S':
      swap();
      nop = 1;
      break;
    case 'D':
      dup();
      nop = 1;
      break;
    case 'C':
      clear();
      nop = 1;
      break;
    case '\n':
      if (!nop) {
	recent = pop();
	printf("\t-> %.8g\n", recent);
      }
      nop = 0;
      break;
    default:
      if (type >= 97 && type <= 120)
	v = type;
      else
	printf("Error: unknown command %s\n", s);
      break;
    }
  }
  return 0;
}

double modulo(double a, double b) {
  double mod;

  if (a < 0)
    a = -a;
  if (b < 0)
    b = -b;

  if (b > a)
    return a;

  for (; a - b >= 0; a -= b)
    ;

  return a;
}

void show() {
  int i, j;
  double top;
  double nums[MAXVAL];


  for (i = 0, j = sp; i < j; i++)
    nums[i] = pop();

  j--;
  top = nums[j];

  printf("Stack:%c", (j < 0) ? '\n' : ' ');
  for (i = j; i >= 0; i--) {
    push(nums[i]);
    printf("%.8g%s", nums[i], (i > 0) ? ", " : "\n");
  }

}

void dup() {
  int i, j, k;
  double nums[MAXVAL];

  for (i = 0, j = sp; i < j; i++)
    nums[i] = pop();

  for (k = 0; k < 2; k++)
    for (i = j - 1; i >= 0; i--)
      push(nums[i]);
}

void swap() {
  double a, b;

  a = pop();
  b = pop();
  push(a);
  push(b);
}

void clear() {
  while (sp > 0)
    pop();
}

int getch(void) {
  // Original implementation from the book
  // return (bufp > 0) ? buf[--bufp] : getchar();

  // Implementation that assumes only on character of push back
  int tmp;

  tmp = buf;
  if (buf != EOF)
    buf = EOF;

  return (tmp != EOF) ? tmp : getchar();
}

void ungetch(int c) {
  // Original implementation from the book
  // if (bufp >= BUFSIZE)
  //  printf("ungetch: too many characters\n");
  // else
  //  buf[bufp++] = c;

  // Implementation that assumes only on character of push back
  if (c == EOF)
    printf("ungetc: Disallowed EOF pushed back\n");
  else
    buf = c;
}

void ungets(char s[]) {
  int i;

  for (i = strlen(s) - 1; i >= 0; i--)
    ungetch(s[i]);
}

int getop(char s[]) {
  int i, c;

  while ((s[0] = c = getch()) == ' ' || c == '\t')
    ;
  s[1] = '\0';
  if (!isdigit(c) && c != '.' && c != '-')
    return c;

  i = 0;
  if (c == '-') {
    if ((c = getch()) == EOF || !isdigit(c)) {
      ungetch(c);
      return '-';
    }
    s[++i] = c;
  }

  if (isdigit(c))
    while (isdigit(s[++i] = c = getch()))
      ;
  if (c == '.')
    while (isdigit(s[++i] = c = getch()))
      ;
  s[i] = '\0';
  if (c != EOF)
    ungetch(c);
  return NUMBER;
}

// Store the last character in a static variable, making getch
// and ungetch unnecessary
int getop_static_var(char s[]) {
  int i, c;

  static int buf = EOF;

  if (buf != EOF) {
    c = buf;
    buf = EOF;
  } else
    c = getchar();

  for (; (s[0] = c) == ' ' || c == '\t'; c = getchar())
    ;
  s[1] = '\0';

  /* while ((s[0] = c = getchar()) == ' ' || c == '\t') */
  /*   ; */
  //s[1] = '\0';

  if (!isdigit(c) && c != '.' && c != '-')
    return c;

  i = 0;
  if (c == '-') {
    if ((c = getchar()) == EOF || !isdigit(c)) {
      buf = c;
      return '-';
    }
    s[++i] = c;
  }

  if (isdigit(c))
    while (isdigit(s[++i] = c = getchar()))
      ;
  if (c == '.')
    while (isdigit(s[++i] = c = getchar()))
      ;
  s[i] = '\0';
  if (c != EOF)
    buf = c;

  return NUMBER;
}

double pop() {
  if (sp > 0)
    return val[--sp];
  else {
    printf("Error: stack empty\n");
    return 0.0;
  }
}

void push(double f) {
  if (sp < MAXVAL)
    val[sp++] = f;
  else
    printf("Error: stack full, can't push %g\n", f);
}
