#ifndef SYMBOL_TABLE_H
#define SYMBOL_TABLE_H

#include <stdio.h>
#include "globals.h"



/* *
 * Adds a new symbol to the linked list.
 * @param head: Pointer to the head pointer of the list (to allow updates).
 * @param name: The label name.
 * @param value: The address (IC/DC).
 * @param is_code/extern/entry: Flags to define the symbol type.
 */
Symbol* add_symbol (Symbol **head, const char *name, int value, int is_code, int is_extern, int is_entry);

/* *
 * Searches for a symbol by its name.
 * @param head: The start of the list.
 * @param name: The name to search for.
 * @return: Pointer to the Symbol node or NULL if not found.
 */
Symbol* find_symbol(Symbol *head, const char *name);


/* Frees all memory allocated for the symbol table. */
void free_symbol_table(Symbol *head);


/**
 * Relocates data symbols by adding the final IC value to their addresses.
 * This is done because during the first pass, DC starts from 0, but in 
 * the final memory image, data must follow the code instructions.
 * @param head A pointer to the first symbol in the linked list.
 * @param ic_final The total number of memory words taken by instructions.
 */
void update_symbol_addresses(Symbol *head, int ic_final);


/**
 * Adds a new external usage record to the list.
 * @param name The name of the external label.
 * @param address The IC address where the label is referenced.
 */
void add_external_usage(const char *name, int address);


/**
 * Frees the memory of the external usages list.
 * Should be called at the end of each file processing in main.
 */
void free_ext_usage_list();


/**
 * Provides access to the head of the external usage linked list.
 * This list tracks every address in the code where an external label was used.
 * * @return A pointer to the head of the ExternalUsage linked list.
 */
ExternalUsage* get_ext_usage_list();



#endif
