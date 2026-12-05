#include "string.h"
#include "../memory/heap.h"
#include "../shell.h"
#include <stddef.h>

int string_compare(const char *a, const char *b) {
  while (*a && *b) {
    if (*a != *b)
      return 0;
    a++;
    b++;
  }

  return *a == '\0' && *b == '\0';
}

void print_prompt(void) {
  terminal_color = COLOR_GREEN;
  terminal_write("root@AditiOS");

  terminal_color = COLOR_WHITE;
  terminal_write(":~$ ");
}

const char *append(const char **a, const char *b) {

  const char *a_ptr = *a;
  const char *b_ptr = b;

  size_t len = 0;

  while (*a_ptr++)
    len++;
  while (*b_ptr++)
    len++;

  char *temp = kmalloc(len + 1);

  if (temp == NULL)
    return NULL;

  char *temp_ptr = temp;

  a_ptr = *a;

  while (*a_ptr)
    *temp_ptr++ = *a_ptr++;

  while (*b)
    *temp_ptr++ = *b++;

  *temp_ptr = '\0';

  return temp;
}

double string_to_double(char *string) {
  double result = 0.0;
  double fraction = 0.1;

  while (*string >= '0' && *string <= '9') {
    result = result * 10.0 + (*string - '0');
    string++;
  }

  if (*string == '.') {
    string++;
    while (*string >= '0' && *string <= '9') {
      result = result + (*string - '0') * fraction;
      fraction *= 0.1;
      string++;
    }
  }

  return result;
}

void double_to_string(double number, char *buffer, int precision) {

  // Separate integer & decimal points
  int index = 0;

  if (number < 0) {
    buffer[index++] = '-';
    number = -number;
  }

  unsigned long long integer = (unsigned long long)number;
  double decimal = number - integer;

  if (integer == 0)
    buffer[index++] = '0';
  else {
    char temp[32];
    int count = 0;

    while (integer > 0) {
      temp[count++] = '0' + (integer % 10);
      integer /= 10;
    }

    while (count > 0)
      buffer[index++] = temp[--count];
  }

  if (precision > 0) {
    buffer[index++] = '.';

    for (int i = 0; i < precision; i++) {
      decimal *= 10.0;

      int digit = (int)decimal;
      buffer[index++] = '0' + digit;

      decimal -= digit;
    }
  }

  buffer[index] = '\0';
}