
/* K&R 5-14, 5-15, 5-16
 *
 * A perhaps needlessly convoluted solution to these problems, but
 * nonetheless they work. 5-17 is gonna go into a different place,
 * since it requires (in my view) a different program architecture,
 * and I rather keep this source as is for future reference.
 *
 * As an addendum, the program supports the '-l' option for calling a
 * 'quicksort' method that uses the Lomuto algorithm, which I
 * implemented as a learning exercise.
 *
 * Note that 'getargs.c' is not used anymore. It contains a very hacky
 * approach for declarative argument parsing (see for yourself if
 * you're interested), that it was apparently buggy (for some reasons
 * unknown to me at this time), but also overkill even if it worked
 * properly. Still, it was neat exercise, so I'll keep here for posterity.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "libextra.h"
#include "strextra.h"

bool foldcase = false;
bool dircmp = false;

typedef struct {
  char **items;
  size_t size;
  size_t cap;
} StringList;

void push(StringList *sl, char *s)
{
  if (sl->size >= sl->cap) {
    if (sl->cap == 0)
      sl->cap = 256;
    else
      sl->cap *= 2;
    sl->items = realloc(sl->items,
			sl->cap * sizeof(char *));
  }
  sl->items[sl->size++] = s;
}

int numcmp(char *s1, char *s2)
{
  double v1, v2;
  v1 = atof(s1);
  v2 = atof(s2);
  if (v1 < v2)
    return -1;
  else if (v1 > v2)
    return 1;
  else
    return 0;
}

int _strcmp(char *s, char *t)
{
  unsigned char cs = *s;
  unsigned char ct = *t;
  for (; true; (cs =  *s++) && (ct =  *t++)) {
    if (dircmp) {
      while (*s && ispunct(cs) || iscntrl(cs))
	cs = *s++;
      while (ct && ispunct(ct) || iscntrl(ct))
	ct = *t++;
    }

    if (foldcase) {
      cs = tolower(cs);
      ct = tolower(ct);
    }

    if (cs == '\0')
      return 0;
    if (cs != ct)
      break;
  }
  if (dircmp) {
    if (ispunct(cs) || iscntrl(cs))
      cs = '\0';
    if (ispunct(ct) || iscntrl(ct))
      ct = '\0';
  }
  return cs - ct;
}

int main(int argc, char *argv[])
{
  StringList args = {0};
  void *cmp = _strcmp;

  bool numcompare = false;
  bool reverse = false;
  bool lomuto = false;
  int sortfields = 0;

  while (--argc > 0 && **argv++)
    if (**argv != '-')
      push(&args, *argv);
    else {
      switch (*++*argv) {
      case 'F': 
	foldcase = true;
	break;
      case 'n': 
	numcompare = true;
	break;
      case 'r': 
	reverse = true;
	break;
      case 'f': 
	foldcase = true;
	break;
      case 'l': 
	lomuto = true;
	break;
      case 'd': 
	dircmp = true;
	break;
      default:
	DIE("Unrecognized option argument -%c", **argv);
      }
    }

  char **arr =  args.items;
  size_t size = args.size;
  if (!args.items) {
    arr =  splitstream(stdin, ',');
    char **arrp = arr;
    size = 0;
    while (*arrp) size++;
  }

  if (numcompare)
      cmp = numcmp;

  if (lomuto)
    LOMUTO_QSORT((void *) arr, size, (void *) cmp);
  else
    HOARE_QSORT((void *) arr, size, (void *) cmp);

  if (reverse)
    reverse_array((void *) arr, size);

  printf("Sorted: ");
  for (int i = 0; i < size; i++)
    printf("%s%s", arr[i], i + 1 < size ? "," : "\n");
}
