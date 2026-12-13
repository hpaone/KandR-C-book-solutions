
#include <stdio.h>
#include <ctype.h>

/*
 * Exercise 4-2 of The C Programming Language.
 * Extend atof to handle scientific notation in the form of an 'e' or
 * an 'E' followed by a possibly negative integer.
*/

int powbase10(int n) {
  int i, res;

  res = 1;
  for (i = 0; i < n; i++)
    res *= 10;
  return res;
}

double atof(char s[]) {
  double val, power, scipower;
  int i, sign, scisign;

  scipower = 1;

  for (i = 0; isspace(s[i]); i++)
    ;
  sign = (s[i] == '-') ? -1 : 1;
  if (s[i] == '+' || s[i] == '-')
    i++;
  for (val = 0.0; isdigit(s[i]); i++)
    val = 10.0 * val + (s[i] - '0');
  if (s[i] == '.')
    i++;
  for (power = 1.0; isdigit(s[i]); i++) {
    val = 10.0 * val + (s[i] - '0');
    power *= 10;
  }

  if (s[i] == 'e' || s[i] == 'E')
    i++;
  scisign = (s[i] == '-') ? -1 : 1;
  if (s[i] == '+' || s[i] == '-')
    i++;
  for (; isdigit(s[i]); i++)
    if (scisign > 0)
      scipower *= powbase10(s[i] - '0');
    else 
      scipower /= powbase10(s[i] - '0');

  return sign * val / power * scipower;
}

int main() {
  char s[] = "35.47e-2";
  printf("%s -> %.4f", s, atof(s));
}
