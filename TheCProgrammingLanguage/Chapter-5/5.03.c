#include <stdio.h>

void my_strcat(char *s, char *t) {

  while (*s != '\0')
    s++;              /* find end of s */
  while (*s++ = *t++) /* copy t */
    ;
}
