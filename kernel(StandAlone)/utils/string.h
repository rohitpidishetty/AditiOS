#ifndef STRING_H
#define STRING_H

int string_compare(const char *a, const char *b);

const char *append(const char **a, const char *b);

void print_prompt(void);

double string_to_double(char *string);

void double_to_string(double number, char *buffer, int precision);

#endif