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

/* getfloat: read next float from input into *pn */
int getfloat(float *pn) {
  int c, sign;
  float power = 1.0f;

  while (isspace(c = getch()))
    ;

  if (!isdigit(c) && c != EOF && c != '+' && c != '-' && c != '.') {
    ungetch(c);
    return 0;
  }

  sign = (c == '-') ? -1 : 1;
  if (c == '+' || c == '-') {
    c = getch();
    if (!isdigit(c) && c != '.') {
      if (c != EOF) {
        ungetch(c);
      }
      return 31;
    }
  }

  *pn = 0.0f;
  while (isdigit(c)) {
    *pn = 10.0f * *pn + (float)(c - '0');
    c = getch();
  }

  if (c == '.') {
    c = getch();
    while (isdigit(c)) {
      *pn = 10.0f * *pn + (float)(c - '0');
      power *= 10.0f;
      c = getch();
    }
  }

  *pn = (float)sign * (*pn / power);
  if (c != EOF) {
    ungetch(c);
  }

  return 100;
}

int main(void) {
  float value = 0.0f;
  int status = getfloat(&value);

  printf("return value: %d\n", status);
  printf("parsed value (*pn): %f\n", value);

  return 0;
}
