#ifndef SECOND_PASS_H
#define SECOND_PASS_H

#include <stdio.h>
#include "globals.h"


/**
 * Executes the second pass of the assembler.
 * Translates instructions to binary, completes label addresses, and generates output files.
 *  @param filename The name of the file to process (without extension).
 * @param symbol_table Pointer to the completed symbol table from the first pass.
 * @return 0 if successful, 1 if errors were encountered.
 */
int process_second_pass(const char *filename, Symbol *symbol_table);



#endif
