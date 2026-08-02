#include "errors.h"
#include "globals.h"
#include <stdio.h>

static int error_found = 0;

/* Receives filename, line number, custom message and the specific error type */
void print_error(const char *filename, int line_num, const char *message, error_type error_code)
{
  printf("ERROR! An error was found in file: %s, line: %d, code: %d, Message: %s\n", filename, line_num, error_code, message);
  error_found = 1;
}

/* Same as error but doesn't set the global error flag */
void print_warning(const char *filename, int line_num, const char *message)
{
  printf("WARNING! File: %s, Line: %d, Message: %s\n", filename, line_num, message);
}

/* Returns 1 if any error occurred since the last reset, 0 otherwise */
int has_error()
{
  return error_found;
}

/* Resets the global error flag to 0 (called before processing a new file) */
void reset_error_flag()
{
  error_found = 0;
}

