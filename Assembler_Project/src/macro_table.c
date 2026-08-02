#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "macro_table.h"
#include "utils.h" 
#include "errors.h"
#include "globals.h"




/**
 * Adds a new macro to the table.
 * @param head Pointer to the head of the macro list.
 * @param name The name of the new macro.
 * @return A pointer to the newly created Macro.
 */
Macro* add_macro(Macro **head, const char *name)
{
  /*Allocate memory for the new node */
  Macro *new_node = (Macro *)malloc(sizeof(Macro));
  
  /* Verify that malloc was able to allocate enough memory for the new macro structure */
  if (new_node == NULL)
  {
    print_error("System", 0, "Memory allocation failed for Macro node", MEMORY_ERROR);
    return NULL;
  }
  
  /*Copy the name safely to the fixed-size array */
  strncpy(new_node->name, name, MAX_LABEL_LENGTH - 1);
  new_node->name[MAX_LABEL_LENGTH - 1] = '\0'; /* Ensure null termination */
    
  /*Initialize fields */
  new_node->content = NULL;
  
  /*Link the new node to the start of the list */
  new_node->next = *head;
  *head = new_node;
  
  return new_node;
}






/**
 * Searches for a macro by its name.
 * @param head The head of the macro list.
 * @param name The name to search for.
 * @return A pointer to the Macro if found, NULL otherwise.
 */
Macro* find_macro(Macro *head, const char *name)
{

  /* Use a temporary pointer to traverse the list without losing the head */
  Macro *current = head;
  
  /* Iterate through the linked list as long as we haven't reached the end */
  while (current != NULL)
  {
    /* Check if the current macro name matches the searched name */
    if (strcmp(current->name,name) == 0)
      return current;
    /* Move to the next macro in the list */  
    current = current->next;
  }
  /* If the loop finished, the macro was not found in the table */
  return NULL;
}


/**
 * Appends a line of code to an existing macro's content.
 * @param macro Pointer to the macro.
 * @param line The line of code to add.
 */
void append_macro_content(Macro *macro, const char *line)
{
  size_t new_len, old_len;
  char *temp;
  
  if (macro == NULL || line == NULL) 
    return;
    
  /*Calculate the current length of the content. 
   If content is NULL, length is 0, otherwise use strlen */
  if(macro->content == NULL)
    old_len = 0;
  else
    old_len = strlen(macro->content);
  
  /*Calculate the new length: old + new line + null terminator */
  new_len = old_len + strlen(line) + 2;
  
  /*Try to reallocate memory using a temporary pointer */
  temp = realloc(macro->content, new_len);
  
  /*Check if realloc succeeded to prevent memory loss */
  if (temp == NULL)
  {
    print_error("System", 0, "Memory reallocation failed for macro content", MEMORY_ERROR);
    return;
  }
  
  /* Update the pointer to the new memory block */
  macro->content = temp;
  
  /*Copy or Append the new line */
  if (old_len == 0)
    strcpy(macro->content, line);/* First line: copy directly into the new buffer */
  else
    strcat(macro->content, line);/* Subsequent lines: append to the end of existing content */
    
  /* Explicitly add a newline character to prevent lines from sticking together */
  strcat(macro->content, "\n");

}



/**
 * Frees all memory allocated for the macro table.
 * @param head The head of the macro list.
 */
void free_macro_table(Macro *head)
{
  Macro *temp;
  
  while (head != NULL)
  {
    /* Save the current node */
    temp = head;
    head = head->next;
    
    /* Free the dynamically allocated string inside the struct */
    if (temp->content != NULL)
      free(temp->content);
    
    /*Free the struct itself */
    free (temp);
  }
}
