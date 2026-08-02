#ifndef MACRO_TABLE_H
#define MACRO_TABLE_H

#include <stdio.h>
#include "globals.h"




/**
 * Adds a new macro to the table.
 * @param head Pointer to the head of the macro list.
 * @param name The name of the new macro.
 * @return A pointer to the newly created Macro.
 */
Macro* add_macro(Macro **head, const char *name);


/**
 * Searches for a macro by its name.
 * @param head The head of the macro list.
 * @param name The name to search for.
 * @return A pointer to the Macro if found, NULL otherwise.
 */
Macro* find_macro(Macro *head, const char *name);

/**
 * Appends a line of code to an existing macro's content.
 * @param macro Pointer to the macro.
 * @param line The line of code to add.
 */
void append_macro_content(Macro *macro, const char *line);

/**
 * Frees all memory allocated for the macro table.
 * @param head The head of the macro list.
 */
void free_macro_table(Macro *head);


#endif
