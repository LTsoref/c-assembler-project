#ifndef OUTPUT_H
#define OUTPUT_H

#include <stdio.h>
#include "globals.h"



/**
 * Generates the output files (.ob, .ent, .ext) for a successfully assembled source file.
 * @param f The base filename (without extension).
 * @param filename The original filename.
 * @param symbol_table Pointer to the symbol table linked list.
 * @param external_usage Pointer to the external usage linked list.
 */
void output_generator (const char *f, const char *filename, Symbol *symbol_table, ExternalUsage *external_usage);



#endif
