#include <ctype.h>
#include <stdio.h>

#define BUFSIZE 100

static char buf[BUFSIZE];
static int bufp = 0;

int getch(void) { return (bufp > 0) ? buf[--bufp] : getchar(); }

void ungetch(int c) {
  if (bufp >= BUFSIZE) {
    fprintf(stderr, "ungetch: too many characters\n");
  } else {
    buf[bufp++] = (char)c;
  }
}

/* getint: get next integer from input into *pn */
int getint(int *pn) {
  int c, sign;

  while (isspace(c = getch()))
    ;

  if (!isdigit(c) && c != EOF && c != '+' && c != '-') {
    ungetch(c);
    return 0;
  }

  sign = (c == '-') ? -1 : 1;
  if (c == '+' || c == '-') {
    if (!isdigit(c = getch())) {
      ungetch(c);
      return 31;
    }
  }

  for (*pn = 0; isdigit(c); c = getch()) {
    *pn = 10 * *pn + (c - '0');
  }

  *pn *= sign;
  if (c != EOF) {
    ungetch(c);
  }

  return c;
}

int main(void) {
  int value = 0;
  int status = getint(&value);

  printf("return value: %d\n", status);
  printf("parsed value (*pn): %d\n", value);

  return 0;
}
