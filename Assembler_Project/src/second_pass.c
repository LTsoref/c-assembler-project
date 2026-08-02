#include <stdio.h>
#include <string.h>
#include <ctype.h>


#include "second_pass.h"
#include "symbol_table.h"
#include "errors.h"
#include "utils.h"   
#include "globals.h"


/**
 * Executes the second pass of the assembler.
 * Translates instructions to binary, completes label addresses, and generates output files.
 * @param filename The name of the file to process (without extension).
 * @param symbol_table Pointer to the completed symbol table from the first pass.
 * @return 0 if successful, 1 if errors were encountered.
 */
int process_second_pass(const char *f, Symbol *symbol_table)
{
  FILE *fp;
  Symbol *s = symbol_table;
  Symbol *found;
  int current_IC = 100;/* Instructions start at address 100 */
  char line [MAX_LINE_LENGTH];
  char filename[MAX_FILENAME_LENGTH];
  char first_word[MAX_LINE_LENGTH];
  char *src_op = NULL;
  char *des_op = NULL;
  char *search_name;
  char *p;
  int line_num = 0;/* Track line number for error reporting */
  
  
  /* Create the .am filename and open it for reading */
  sprintf(filename, "%s.am", f);
  fp = fopen(filename, "r");
  
  if (fp == NULL) 
  {
    /* Report system error using the project's error handling style */
    print_error(filename, 0, "Failed to open .am file for reading", FILE_NOT_FOUND);
    return SYNTAX_ERROR; /* Exit function since we can't proceed without the object file */
  }
  
  /* Read the file line by line until EOF */
  while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) 
  { 
    clean_line(line);
    line_num++;
    
    if (is_comment_or_empty(line))
      continue;
      
    p = line;
    sscanf(p, "%s", first_word);
    
    
    /* Skip label definitions as they were handled in the first pass */
    if (first_word[strlen(first_word)-1] == ':')
    {
      p = strchr(p, ':') + 1;
      while (isspace((unsigned char)*p))
        p++;
      if (sscanf(p, "%s", first_word) != 1)
        continue;
    }
    
    /* Handle .entry directive: mark the symbol to be exported */
    if (strcmp(first_word, ".entry") == 0)
    {
      p = strstr(p, ".entry") + 6;
      /* Skips all whitespace between words */
      while (isspace((unsigned char)*p)) 
        p++;
        
      if (sscanf(p, "%s", first_word) == 1) 
      {
        found = find_symbol(symbol_table, first_word);
        if (found != NULL) 
        {
          if (found->is_extern == 1) 
            print_error(filename, line_num, "Cannot use .entry on an .extern symbol", SYNTAX_ERROR);
          else 
              found->is_entry = 1;
      }
        else
            print_error(filename, line_num, "Entry label not defined", UNDEFINED_LABEL);
      }
      continue;
    }
    
    /* Skip other directives (.data, .string, etc.) as they were handled in the first pass */
    if (first_word[0] == '.')
      continue;
    
    /* Tokenize instruction to get operands */
    p = strtok(p, " \t\n,");
    src_op = strtok(NULL, " \t\n,");
    des_op = strtok(NULL, " \t\n,");
    
    
    /* Labels left unresolved in pass 1 are now completed using the symbol table.
     * Direct addressing (mode 1): store the symbol's absolute address (R or E).
     * Relative addressing (mode 2): store the signed distance to the target (A). */
    if (src_op != NULL && !is_register(src_op))
    {
      if (get_addressing_mode(src_op) == DIRECT || get_addressing_mode(src_op) == RELATIVE)
      {
        /* Check if it's relative addressing to skip the '%' character */
        if (get_addressing_mode(src_op) == RELATIVE)
          search_name = src_op + 1; /* Start from the second character */
        else 
          search_name = src_op;     /* Use the name as is */
        
        /* Now search the symbol table with the cleaned name */
        s = find_symbol(symbol_table, search_name);
        if (s != NULL)
        {
          /* Handle Direct Addressing (Mode 1) */
          if (get_addressing_mode(src_op) == DIRECT) 
          {
            if (s->is_extern == 1)
            {
              /* Store address as External (E): value is filled in by the linker */
              code_image[current_IC + 1] = s->value & WORD_MASK;
              are_image[current_IC + 1] = EXTERNAL; 
              add_external_usage(search_name, current_IC + 1);
            }
            else
            {
              /* Store address as Relocatable (R): adjusted by loader at load time */
              code_image[current_IC + 1] = s->value & WORD_MASK;
              are_image[current_IC + 1] = RELOCATABLE;
            }
          }
          /* Handle Relative Addressing (Mode 2) */
          else if (get_addressing_mode(src_op) == RELATIVE)
          {
             /* Relative addressing on an external symbol is illegal --
             * the distance to an external label is unknown at assembly time. */
            if (s->is_extern == 1)
              print_error(filename, line_num,
                "Relative addressing cannot be used with an external symbol", SYNTAX_ERROR);
            else
            {
              code_image[current_IC + 1] = ((s->value - (current_IC + 1)) & WORD_MASK);
              are_image[current_IC + 1] = ABSOLUTE;
            }
          }
        }
        else
          print_error(filename, line_num, "Undefined label used as operand", UNDEFINED_LABEL);
      }
    }
      
    /* Resolve Destination Operand if it is a Label */
    if (des_op != NULL && !is_register(des_op))
    {
      /* Case 1: Instruction has two operands */
      if (src_op != NULL)
      {
        if (get_addressing_mode(des_op) == DIRECT || get_addressing_mode(des_op) == RELATIVE)
          {
            /* Check if it's relative addressing to skip the '%' character */
            if (get_addressing_mode(des_op) == RELATIVE) 
              search_name = des_op + 1; /* Skip the '%' */
            else 
              search_name = des_op;     /* Use the name as is */

            /* Search the symbol table with the cleaned name */
            s = find_symbol(symbol_table, search_name);
            if ( s != NULL)
            {
              if(get_addressing_mode(des_op) == DIRECT)
              {
                if (s->is_extern == 1)
                {
                  code_image[current_IC + 2] = s->value & WORD_MASK;
                  are_image[current_IC + 2] = EXTERNAL;
                  add_external_usage(search_name, current_IC+2);
                }
                else
                {
                  code_image[current_IC + 2] = s->value & WORD_MASK;
                  are_image[current_IC + 2] = RELOCATABLE;
                }
              }
              else if(get_addressing_mode(des_op) == RELATIVE)
              {
                /* Relative addressing on an external symbol is illegal --
                 * the distance to an external label is unknown at assembly time. */
                if (s->is_extern == 1)
                  print_error(filename, line_num,
                    "Relative addressing cannot be used with an external symbol", SYNTAX_ERROR);
                else
                {
                  code_image[current_IC + 2] = ((s->value - (current_IC + 2)) & WORD_MASK);
                  are_image[current_IC + 2] = ABSOLUTE;
                }
              }
            }
            else
              print_error(filename, line_num, "Undefined label used as operand", UNDEFINED_LABEL);
          }    
        }
        /* Case 2: Instruction has only one operand (the destination) */
        else
        {
          if (get_addressing_mode(des_op) == DIRECT || get_addressing_mode(des_op) == RELATIVE)
          {
            /* Check if it's relative addressing to skip the '%' character */
            if (get_addressing_mode(des_op) == RELATIVE) 
              search_name = des_op + 1; /* Skip the '%' */
            else 
              search_name = des_op;     /* Use the name as is */

            /* Search the symbol table with the cleaned name */
            s = find_symbol(symbol_table, search_name);
            if ( s != NULL)
            {
              if (get_addressing_mode(des_op) == DIRECT)
              {
                if (s->is_extern == 1)
                {
                  /* Use EXTERNAL and ensure the clean search_name is used for the .ext file */
                  code_image[current_IC + 1] = s->value & WORD_MASK;
                  are_image[current_IC + 1] = EXTERNAL;
                  add_external_usage(search_name, current_IC+1);
                }
                else
                {
                  code_image[current_IC + 1] = s->value & WORD_MASK;
                  are_image[current_IC + 1] = RELOCATABLE;
                }
              }
              else if(get_addressing_mode(des_op) == RELATIVE)
              {
                /* Relative addressing on an external symbol is illegal --
                 * the distance to an external label is unknown at assembly time. */
                if (s->is_extern == 1)
                  print_error(filename, line_num,
                    "Relative addressing cannot be used with an external symbol", SYNTAX_ERROR);
                else
                {
                  code_image[current_IC + 1] = ((s->value - (current_IC + 1)) & WORD_MASK);
                  are_image[current_IC + 1] = ABSOLUTE;
                }
              }
            }
            else
              print_error(filename, line_num, "Undefined label used as operand", UNDEFINED_LABEL);
          }
        }
      }
   
    /* Update the Instruction Counter based on instruction length */
    if (first_word[0] != '.')
      current_IC += calculate_L(get_opcode(first_word, line_num, filename), src_op, des_op);
  }
  
  fclose (fp);
  /* Return error status accumulated during the pass */
  return has_error();
  
  
}
 
