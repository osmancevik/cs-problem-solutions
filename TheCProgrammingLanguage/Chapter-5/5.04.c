#include <stdio.h>

int stend(char *s, char *t);

int main(void) {
  char s[] = "osman ";
  char t[] = " ";
  char *sptr = s;
  char *tptr = t;

  stend(sptr, tptr);
}

int stend(char *s, char *t) {
  int s_count = 0;
  int t_count = 0;
  char *t_first = t;

  while (*s != '\0') {
    s++;
    s_count++;
  }

  while (*t != '\0') {
    t++;
    t_count++;
  }

  if (t_count > 0 && t_count <= s_count) {
    do {
      if (*--t != *--s) {
        puts("return value 0. not same");
        return 0;
      }
    } while (t != t_first);
    puts("all done");
    return 1;
  }

  puts("hell nah. t larger then s");
  return 0;
}
