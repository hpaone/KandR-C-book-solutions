
/*
 * Exercise 5-8 of The C Programming Language.
 * Error handling for the day_of_year and month_day functions.
*/

#include <stdio.h>

int day_of_year(int, int, int);
int month_day(int, int, int*, int*);

int main() {
  int control, invalid_day_of_year, invalid_month_day;
  int *pmonth, *pday;

  control = day_of_year(1970, 12, 31);
  invalid_day_of_year = day_of_year(1970, 2, 31);
  invalid_month_day = month_day(1970, 400, pmonth, pday);

  printf("Control: %d\n", control);
  printf("Invalid day of year (31 of February): %d\n", invalid_day_of_year);
  printf("Invalid day of month (day 400): %d\n", invalid_day_of_year);
}

static char daytab[2][13] = {
  {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31},
  {0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31}
};

int day_of_year(int year, int month, int day) {
  int i, leap;

  if (year < 1 || month < 1 || month > 12 || day < 1 || day > 31)
    return -1;

  leap = year % 4 == 0 && year % 100 != 0 || year % 400 == 0;
  if (day > daytab[leap][month])
    return -1;
  for (i = 1; i < month; i++)
    day += daytab[leap][i];
  return day;
}

int month_day(int year, int yearday, int *pmonth, int *pday) {
  int i, leap;

  if (year < 1 || yearday < 1 || yearday > 365)
    return -1;

  leap = year % 4 == 0 && year % 100 != 0 || year % 400 == 0;
  for (i = 1; yearday > daytab[leap][i]; i++)
    yearday -= daytab[leap][i];
  *pmonth = i;
  *pday = yearday;
  return 0;
}
