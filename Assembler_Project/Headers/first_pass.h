#ifndef FIRST_PASS_H
#define FIRST_PASS_H

#include <stdio.h>
#include "globals.h"

/**
 * Executes the first pass of the assembler.
 * @param filename The name of the file to process (without extension).
 * @param symbol_table A pointer to the head of the symbol table.
 * @return 0 if successful, 1 if errors were encountered.
 */
int process_first_pass(const char *filename, Symbol **symbol_table);


/* Returns 0 for success, 1 for error */
int analyze_line(char *line, int line_num, const char *filename, Symbol **symbol_table);

/* Handles directives like .data, .string, .extern */
int handle_directive(char *line, int line_num, const char *filename, Symbol **symbol_table, int has_label, const char *label_name);

/* Handles instructions like mov, add, jmp */
int handle_instruction(char *line, int line_num, const char *filename, Symbol **symbol_table, int has_label, const char *label_name);


#endif 
