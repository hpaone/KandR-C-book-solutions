
/*
 * Exercise 4-10 of The C Programming Language.
 * Adapt the calculator program to use getline. Since the getline
 * function is defined in C library, I used the name mygetline to
 * avoid collision.
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include <string.h>

#define MAXOP 100
#define NUMBER '0'
#define MAXVAL 100
#define MAXNUM 100
#define BUFSIZE 100
#define MAXVARS 26

char buf;
int sp = 0;
double val[MAXVAL];

double modulo(double, double);
int mygetline(char [], int);
int getch(void);
double pop(void);
void push(double);
void show();
void dup(void);
void swap(void);
void clear(void);

int main() {
  int i, j, nop;
  double op2, recent;
  char type, v;
  char s[MAXOP];
  char n[MAXNUM];
  double vars[MAXVARS];

  for (i = 0; i < MAXVARS; i++)
    vars[i] = 0;

  recent = nop = 0;
  v = '\0';

  while (mygetline(s, MAXVAL) == 0)
    for (i = j = 0; s[i] != '\0'; i++, j = 0) {
      if (s[i] == ' ' || s[i] == '\t')
	continue;

      type = s[i];
      if (isdigit(s[i]) || (s[i] == '-' && s[i + 1] < MAXVAL &&
			    s[i + 1] != '\0' && isdigit(s[i + 1]))) {
        if (s[i] == '-') {
	  n[j++] = '-';
	  i++;
        }
        while (isdigit(s[i]))
	  n[j++] = s[i++];
        if (s[i] == '.') {
	  n[j++] = '.';
	  while (isdigit(s[++i]))
	    n[j++] = s[i];
        }
	n[j] = '\0';
	type = NUMBER;
	i--;
      }

      if (type >= 97 && type <= 120)
	push(vars[type -  97]);

      switch (type) {
      case NUMBER:
	push(atof(n));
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
	for (j = 0; j < MAXVARS; j++) {
	  printf("%c = %.8g%s", j + 97, vars[j],
		 (j == MAXVARS - 1) ? "\n" : ", ");
	  if ((j + 1) % 4 == 0)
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

int mygetline(char s[], int max) {
  int i, c;

  i = 0;
  while ((c = getchar()) != '\n') {
    if (i == max) {
      s[i - 1] = '\0';
      return 1;
    }

    if (c == EOF) {
      s[i] = '\0';
      return -1;
    }
    s[i++] = c;
  }

  if (i == max)
    i--;
  else if (c == '\n')
    s[i++] = '\n';

  s[i] = '\0';
  return 0;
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
  return getchar();
}

void ungetch(int c) {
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
