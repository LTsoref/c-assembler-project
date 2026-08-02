#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#include "symbol_table.h"
#include "errors.h"
#include "globals.h"

/**
 * Searches for a symbol by its name.
 * @param head: The start of the list.
 * @param name: The name to search for.
 * @return: Pointer to the Symbol node or NULL if not found.
 */
Symbol* find_symbol(Symbol *head, const char *name)
{
  /* Use a temporary pointer to traverse the list without losing the head */
  Symbol *current = head;
  
  /* Iterate through the linked list as long as we haven't reached the end */
  while (current != NULL)
  {
    /* Check if the current symbol name matches the searched name */
    if (strcmp(current->name,name) == 0)
      return current;
    /* Move to the next symbol in the list */  
    current = current->next;
  }
  /* If the loop finished, the symbol was not found in the table */
  return NULL;
}


/**
 * Adds a new symbol to the linked list.
 * @param head: Pointer to the head pointer of the list (to allow updates).
 * @param name: The label name.
 * @param value: The address (IC/DC).
 * @param is_code/extern/entry: Flags to define the symbol type.
 */
Symbol* add_symbol (Symbol **head, const char *name, int value, int is_code, int is_extern, int is_entry)
{
  Symbol *new_node;
  
  /* Check if symbol already exists */
  if (find_symbol(*head, name) != NULL)
  {
    print_error("Symbol Table", 0, "Symbol already defined", SYNTAX_ERROR);
    return NULL;
  }
  
  /*Allocate memory for the new node */
  new_node = (Symbol *)malloc(sizeof(Symbol));
  
  /* Verify that malloc succeeded */
  if (new_node == NULL)
  {
    print_error("System", 0, "Memory allocation failed for Symbol node", MEMORY_ERROR);
    return NULL;
  }
  
  /* Fill the new node with data */
  strcpy(new_node->name, name); 
  new_node->value = value;
  new_node->is_code = is_code;
  new_node->is_extern = is_extern;
  new_node->is_entry = is_entry;
  
  /* Link the new node to the END of the list */
  new_node->next = NULL;
  if (*head == NULL)
    *head = new_node;
  else
  {
    Symbol *tail = *head;
    while (tail->next != NULL)
      tail = tail->next;
    tail->next = new_node;
  }
  
  return new_node;
}






/* Frees all memory allocated for the symbol table. */
void free_symbol_table(Symbol *head)
{
  Symbol *temp;
  
  while (head != NULL)
  {
    /* Save the current node */
    temp = head;
    head = head->next;
    
    /*Free the struct itself */
    free (temp);
  }
}


/**
 * Relocates data symbols by adding the final IC value to their addresses.
 * This is done because during the first pass, DC starts from 0, but in 
 * the final memory image, data must follow the code instructions.
 * @param head A pointer to the first symbol in the linked list.
 * @param ic_final The total number of memory words taken by instructions.
 */
void update_symbol_addresses(Symbol *head, int ic_final)
{
  /* Create a temporary pointer to traverse the list without losing the head */
  Symbol *current = head;
  

  while (current != NULL)
  {
    /* Update only data symbols (is_code == 0 and not external).
     * Their DC-relative addresses must be shifted to follow the code image. */
    if (current->is_code == 0 && current->is_extern == 0)
      /* Add both the IC and the initial offset 100 to data symbols */
      current->value += ic_final;
     
    /* Advance to the next node in the linked list */ 
    current = current->next;
  }
}


/* Global pointer to the external usages list */
ExternalUsage *ext_usage_head = NULL;

/**
 * Adds a new external usage record to the list.
 * @param name The name of the external label.
 * @param address The IC address where the label is referenced.
 */
void add_external_usage(const char *name, int address) 
{
  ExternalUsage *new_node = (ExternalUsage *)malloc(sizeof(ExternalUsage));
  if (new_node == NULL) 
  {
    print_error("System", 0, "Memory allocation failed for ExternalUsage", MEMORY_ERROR);
    return;
  }

  strcpy(new_node->name, name);
  new_node->address = address;
  new_node->next = NULL;
  if (ext_usage_head == NULL)
    ext_usage_head = new_node;
  else
  {
    ExternalUsage *tail = ext_usage_head;
    while (tail->next != NULL)
      tail = tail->next;
    tail->next = new_node;
  }
}

/**
 *Frees the memory of the external usages list.
 * Should be called at the end of each file processing in main.
 */
void free_ext_usage_list() 
{
  ExternalUsage *temp;
  while (ext_usage_head != NULL) 
  {
    temp = ext_usage_head;
    ext_usage_head = ext_usage_head->next;
    free(temp);
  }
}


/**
 * Provides access to the head of the external usage linked list.
 * This list tracks every address in the code where an external label was used.
 * * @return A pointer to the head of the ExternalUsage linked list.
 */
ExternalUsage* get_ext_usage_list()
{
    /* The list is built during the second pass via add_external_usage() */
    return ext_usage_head;
}


