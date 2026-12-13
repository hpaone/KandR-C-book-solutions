#ifndef STREXTRA_H
#define STREXTRA_H

#include <stdio.h>

char *ltrim(char *);
char *rtrim(char *);
char *trim(char *);
char **splitstream(FILE *, char);
char lowerc(char c);

#endif
