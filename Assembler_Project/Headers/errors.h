#ifndef ERRORS_H
#define ERRORS_H

#include <stdio.h>

/* Define the error types first so they can be used in functions */
typedef enum 
{
   SUCCESS = 0,       
   SYNTAX_ERROR = 1,    
   UNDEFINED_LABEL = 2,
   MEMORY_ERROR = 3,
   INVALID_OPCODE = 4,  
   FILE_NOT_FOUND = 5  
} error_type;




/* Receives filename, line number, custom message and the specific error type */
void print_error(const char *filename, int line_num, const char *message, error_type error_code);

/* Same as error but doesn't set the global error flag */
void print_warning(const char *filename, int line_num, const char *message);

/* Returns 1 if any error occurred since the last reset, 0 otherwise */
int has_error(); 

/* Resets the global error flag to 0 (called before processing a new file) */
void reset_error_flag();

#endif
