#include <stdio.h>
#include <string.h>

#define MAX_WORD 100

void itoa(int, char[], int);
static void reverse(char[]);

int main(void) {
  int number = -4563;
  char word[MAX_WORD];

  int itoa_counter = 0;
  itoa(number, word, itoa_counter);
}

void itoa(int number, char word[], int itoa_counter) {

  if (number < 0 && itoa_counter == 0) {
    word[itoa_counter++] = '-';
    number = -number;
  }

  if ((number / 10) > 0) {
    word[itoa_counter++] = number % 10 + '0';
    number /= 10;
    itoa(number, word, itoa_counter);
  } else {
    word[itoa_counter++] = number + '0';
    word[itoa_counter] = '\0';
    reverse(word);
    puts(word);
  }
}

static void reverse(char s[]) {
  size_t i = 0;
  size_t j = strlen(s);
  if (j == 0) {
    return;
  }
  j--;
  while (i < j) {
    char tmp = s[i];
    s[i] = s[j];
    s[j] = tmp;
    i++;
    j--;
  }
}
