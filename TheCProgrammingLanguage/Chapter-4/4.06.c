#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_OPERAND_SIZE 100
#define NUMBER_TOKEN '0'
#define MAX_STACK_DEPTH 100
#define INPUT_BUFFER_SIZE 100

int get_next_operator(char output_buffer[]);
void push(double value);
double pop(void);
int get_char(void);
void unget_char(int character);

/* Value stack */
int stack_index = 0;
double value_stack[MAX_STACK_DEPTH];

/* Input buffer for pushed-back characters */
char input_buffer[INPUT_BUFFER_SIZE];
int buffer_index = 0;

/* Reverse Polish Notation (RPN) calculator */
int main(void) {
  int token_type;
  double second_operand;
  char operand_str[MAX_OPERAND_SIZE];
  char variable[26];
  double last_value = 0;
  int var = 0;

  while ((token_type = get_next_operator(operand_str)) != EOF) {
    switch (token_type) {
    case NUMBER_TOKEN:
      push(atof(operand_str));
      break;
    case '+':
      push(pop() + pop());
      break;
    case '*':
      push(pop() * pop());
      break;
    case '-':
      /* Pop second operand first because subtraction order matters */
      second_operand = pop();
      push(pop() - second_operand);
      break;
    case '/':
      /* Pop second operand first because division order matters */
      second_operand = pop();
      if (second_operand != 0.0) {
        push(pop() / second_operand);
      } else {
        printf("error: zero divisor\n");
      }
      break;
    case '=':
      pop(); /* Harf okunduğunda yığına itilen eski değeri çöpe at */
      if (var >= 'A' && var <= 'Z') {
        variable[var - 'A'] = pop();
      } else {
        printf("error: no variable name\n");
      }
      break;
    case 'v': /* En son yazdırılan değeri yığına ekle */
      push(last_value);
      break;
    case '\n':
      last_value = pop();
      printf("\tResult: %.8g\n", last_value);
      break;
    default:
      if (token_type >= 'A' && token_type <= 'Z') {
        push(variable[token_type - 'A']);
      } else {
        printf("error: unknown command %s\n", operand_str);
      }
      break;
    }
    var = token_type;
  }

  /* Print remaining result if input ended without a newline */
  if (stack_index > 0) {
    printf("\tResult: %.8g\n", pop());
  }

  return 0;
}

/* Push a value onto the stack */
void push(double value) {
  if (stack_index < MAX_STACK_DEPTH) {
    value_stack[stack_index++] = value;
  } else {
    printf("error: stack full, can't push %g\n", value);
  }
}

/* Pop and return the top value from the stack */
double pop(void) {
  if (stack_index > 0) {
    return value_stack[--stack_index];
  } else {
    printf("error: stack empty\n");
    return 0.0;
  }
}

/* Read the next operator or numeric operand */
int get_next_operator(char output_buffer[]) {
  int index, current_char;

  /* Skip spaces and tabs */
  while ((output_buffer[0] = current_char = get_char()) == ' ' ||
         current_char == '\t') {
  }
  output_buffer[1] = '\0';

  /* Return immediately if it is not a number */
  if (!isdigit(current_char) && current_char != '.') {
    return current_char;
  }

  index = 0;

  /* Collect integer part */
  if (isdigit(current_char)) {
    while (isdigit(output_buffer[++index] = current_char = get_char())) {
    }
  }

  /* Collect fractional part */
  if (current_char == '.') {
    while (isdigit(output_buffer[++index] = current_char = get_char())) {
    }
  }

  output_buffer[index] = '\0';

  /* Push back the extra character read after the number */
  if (current_char != EOF) {
    unget_char(current_char);
  }

  return NUMBER_TOKEN;
}

/* Get a character from the buffer if available, otherwise from stdin */
int get_char(void) {
  return (buffer_index > 0) ? input_buffer[--buffer_index] : getchar();
}

/* Push a character back into the input buffer */
void unget_char(int character) {
  if (buffer_index >= INPUT_BUFFER_SIZE) {
    printf("unget_char: too many characters\n");
  } else {
    input_buffer[buffer_index++] = character;
  }
}
