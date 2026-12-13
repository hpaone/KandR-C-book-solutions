
/*
 * Count and print characters as a histogram.
 *
 * TODO:
 * - Print a frequency for every character. 
 * - Add options for both horizontal and vertical histograms.
 * - Read input from a file
 * - Read input from STDIN
*/

#include <stdio.h>

int main() {
  /* 
   * Count occurrence of digits, blank characters and any other
   * remaining characters.
  */

  int ndigit[10];
  int i, j, c, nwhite, nother;
  nwhite = nother = 0;

  for (int i = 0; i < 10; ++i)
    ndigit[i] = 0;

  while ((c = getchar()) != EOF)
    if (c >= '0' && c <= '9')
      ++ndigit[c - '0'];
    else if (c == ' ' || c == '\n' || c == '\t')
      ++nwhite;
    else
      ++nother;

  //------------------------------------------------------------
  // Print a vertical histogram of the collected data

  // Find out the most recurrent digit
  int max = 0;
  for (i = 0; i < 10; ++i)
    if (ndigit[i] > max)
      max = ndigit[i];

  int hgram_hor[10][max];
  int hgram_vert[max][10];

  // Fill up an horizontal representation of the histogram
  for (i = 0; i < 10; ++i)
    for (j = 0; j < max; ++j)
      if (j < ndigit[i])
        hgram_hor[i][j] = '|';
      else
        hgram_hor[i][j] = ' ';

  // Transpose the horizontal histogram and reverse it
  int count = max - 1;
  for (i = 0; i < 10; ++i, count = max - 1)
    for (j = 0; j < max; ++j)
      hgram_vert[j][i] = hgram_hor[i][count--];

  printf("\n----------------------------------------------\n");
  
  for (i = 0; i < max; ++i) {
    for (j = 0; j < 10; ++j)
      printf("%lc ", hgram_vert[i][j]);
    printf("\n");
  }

  for (i = 0; i < 10; ++i)
    printf("%d ", i);

  printf("\n----------------------------------------------\n");
}
