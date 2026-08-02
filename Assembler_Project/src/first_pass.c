#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#include "first_pass.h"
#include "symbol_table.h"
#include "errors.h"
#include "utils.h"   
#include "globals.h"




/**
 * Executes the first pass of the assembler.
 * @param filename The name of the file to process (without extension).
 * @param symbol_table A pointer to the head of the symbol table.
 * @return 0 if successful, 1 if errors were encountered.
 */
int process_first_pass (const char *f, Symbol **symbol_table)
{
  FILE *fp;
  char line[MAX_LINE_LENGTH];
  int error_found = SUCCESS; /* Initialize error flag to SUCCESS (0) */
  int line_num = 0;
  char filename_am[MAX_FILENAME_LENGTH];

  /* Create the .am filename */
  sprintf(filename_am, "%s.am", f);
  
  /* Open the .am file for reading */
  fp = fopen(filename_am, "r");
  if (fp == NULL)
  {
    /* Report error if file cannot be opened and stop first pass */
    print_error(filename_am, 0, "Could not open .am file for first pass", FILE_NOT_FOUND);
    return SYNTAX_ERROR;
  }    
    
   
    /* Read the file line by line until EOF */
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) 
    {
      line_num++ ;
      
      /*Clean the line for unnecessary spaces tabs ext...*/
      clean_line(line);
      
      /* Skip empty lines or comments */
      if (is_comment_or_empty(line))
        continue;
      
      /* Analyze the current line. If a syntax error is found, update the error flag */
      if (analyze_line(line, line_num, filename_am, symbol_table) != SUCCESS)
        error_found = 1;
    }
    
     /* Close the file */
     fclose(fp);
      
     /*Check for memory overflow before proceeding */ 
     if ((IC + DC) > (MEMORY_SIZE - INITIAL_IC))
     {
        print_error(filename_am, 0, "Memory overflow: code and data exceed available memory", MEMORY_ERROR);
        error_found = 1;
     }
     
    /*Update data symbol addresses in the symbol table */
    update_symbol_addresses(*symbol_table, IC);
    
    /* Return the error status (0 if clean, 1 if errors found) */ 
    return error_found;
}




/**
 * Analyzes a single line from the .am source file.
 * Determines whether the line is a label, directive, or instruction
 * and delegates to the appropriate handler.
 * @param line The source line to analyze (already cleaned).
 * @param line_num The line number in the file (for error reporting).
 * @param filename The name of the file being processed.
 * @param symbol_table Pointer to the symbol table head pointer.
 * @return SUCCESS (0) if the line is valid, SYNTAX_ERROR (1) otherwise.
 */
int analyze_line(char *line, int line_num, const char *filename, Symbol **symbol_table)
{
  char label_name[MAX_LABEL_LENGTH + 1];
  char first_word[MAX_LINE_LENGTH];
  int has_label = 0;
  int len;
  char *p = line;
  
  /* Skip leading whitespaces */
    while (*p && isspace((unsigned char)*p))
      p++;
    if (*p == '\0')
      return SUCCESS;
      
    /* Extract first word using sscanf */
    if (sscanf(p, "%s", first_word) != 1) 
      return SUCCESS;
    
  len = strlen(first_word);
  /* Check if it's a label (ends with ':') */
  if (first_word[len-1] == ':')
  {
    first_word[len-1] = '\0';
    
    /* Validate label name using the function from utils.c */
    if (is_label(first_word) == 0)
    {
      print_error(filename, line_num, "Invalid label name", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
    
    has_label = 1;
    strcpy(label_name, first_word);

    /* Move pointer p forward, past the label and the ':' */
    p = strchr(p, ':') + 1;
    while (*p && isspace((unsigned char)*p)) 
      p++;
      
    /* Check if the line ends after the label */
    if (*p == '\0' || *p == '\n') 
    {
      print_error(filename, line_num, "Label must be followed by instruction or directive", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }  
  }
  
  /* Skip leading whitespaces before checking for Directive or Instruction  */
  while (*p && isspace((unsigned char)*p))
    p++;
  
  /* Determine if it's a Directive or Instruction */
if (*p == '.') /* Directives start with a dot (e.g., .data) */
      return handle_directive(p, line_num, filename, symbol_table, has_label, label_name);

    else /* It's an instruction (e.g., mov, add) */
      return handle_instruction(p, line_num, filename, symbol_table, has_label, label_name);
}



/**
 * Handles directive lines (.data, .string, .entry, .extern).
 * Stores data values in the data image and registers labels in the symbol table.
 * @param line Pointer to the directive part of the source line.
 * @param line_num The line number (for error reporting).
 * @param filename The name of the file being processed.
 * @param symbol_table Pointer to the symbol table head pointer.
 * @param has_label 1 if a label was defined on this line, 0 otherwise.
 * @param label_name The label name (valid only if has_label == 1).
 * @return SUCCESS (0) or SYNTAX_ERROR (1).
 */
int handle_directive(char *line, int line_num, const char *filename, Symbol **symbol_table, int has_label, const char *label_name)
{
  char directive_type[MAX_LINE_LENGTH];
  char extern_label[MAX_LABEL_LENGTH];
  char entry_label[MAX_LABEL_LENGTH];
  char extra[MAX_LINE_LENGTH];
  char *p = line;
  char *data_ptr;
  char *end_ptr;
  int val;
       
  /*Extract first word using sscanf */
  if (sscanf(p, "%s", directive_type) != 1)
    return SUCCESS;
  
  /* Handle .data or .string: Add label with current DC if exists */
  if (strcmp(directive_type, ".data") == 0 || strcmp(directive_type, ".string") == 0)
  {
    /* If a label is present, add it to the symbol table with current DC */
    if (has_label == 1)
    {
      /* Attributes: value = DC, is_code = 0, is_extern = 0, is_entry = 0 */
      if (add_symbol(symbol_table, label_name, DC, 0, 0, 0) == NULL) 
        return SYNTAX_ERROR;
    }
  }
  /* Case: .extern or .entry - warn user if they provided a label at start of line */
  else if (has_label == 1)
    print_warning(filename, line_num, "Label at the beginning of .extern/.entry is ignored");
  
  /* Process .data directive */
  if (strcmp(directive_type, ".data") == 0) 
  {
    /* Ensure the ".data" string exists before moving the pointer */
    data_ptr = strstr(p, ".data");
    if (data_ptr != NULL)
      p = data_ptr + 5;/* Move past ".data" */
    
    
    
    while (*p != '\0' && *p != '\n')
    {
    
      /* Skip whitespace only — skipping commas here would hide syntax errors */
      while (*p && isspace((unsigned char)*p))
        p++;

      /* A leading or consecutive comma is a syntax error */
      if (*p == ',')
      {
        print_error(filename, line_num, "Illegal comma in .data directive", SYNTAX_ERROR);
        return SYNTAX_ERROR;
      }
      
      
      if (*p != '\0' && *p != '\n' && *p != ';')
      {
        val = (int)strtol(p, &end_ptr, 10);
        if (end_ptr == p)
        {
          print_error(filename, line_num, "Invalid (non-numeric) value in .data directive", SYNTAX_ERROR);
          return SYNTAX_ERROR;
        }
        p = end_ptr;
        /* Store the 12-bit value in the data image */
        data_image[DC] = (Word)(val & WORD_MASK);
        DC++; /* Found a number, increment DC by 1 word */
        
        /* Skip whitespace after the number */
        while (*p && isspace((unsigned char)*p))
          p++;

        /* End of line after a valid number - exit the loop cleanly */
        if (*p == '\0' || *p == '\n')
          break;

        /* Consume the comma separator before the next number */
        if (*p == ',')
        {
          p++;
          while (*p && isspace((unsigned char)*p))
            p++;
          if (*p == '\0' || *p == '\n')
          {
            print_error(filename, line_num, "Trailing comma in .data directive", SYNTAX_ERROR);
            return SYNTAX_ERROR;
          }
        }
       
       } 
     }
   }
  
  /* Process .string directive */
  else if (strcmp(directive_type, ".string") == 0)
  {
    /* Find first appearance of quotes */
    p = strchr(p, '"');
    if (p == NULL)
    {
      print_error(filename, line_num, "Missing opening quote in .string directive", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
    
    p++;/* Move inside the string content */
    while (*p != '"' && *p != '\0' && *p != '\n')
    {
      /* Each character takes one memory word */
      data_image[DC] = (Word)(*p & WORD_MASK);
      DC++;
      p++;
    }
    /* Check if the quote ended with '"' */
    if (*p != '"')
    {
      print_error(filename, line_num, "Missing closing quote in .string directive", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
    
    /* Add null terminator (0) at the end of the string */
    data_image[DC] = 0;
    DC++;
    
  }
  
  /* Process .extern directive */
  else if (strcmp(directive_type, ".extern") == 0)
  {
    p = strstr(p, ".extern") + 7;
    
    /* Extract the label name following the .extern directive */
    if (sscanf(p, "%s", extern_label) == 1) 
    {
      /* If symbol already declared as extern, skip silently - not an error per spec */
      if (find_symbol(*symbol_table, extern_label) == NULL)
          add_symbol(symbol_table, extern_label, 0, 0, 1, 0);
    }  
  }
  
  /* Process .entry directive (marked for pass 2) */
  else if (strcmp(directive_type, ".entry") == 0)
  {   
    /* Skip to the arguments after ".entry" */
    p = strstr(p, ".entry") + 6;

    /* Try to extract the label name */
    if (sscanf(p, "%s", entry_label) != 1)
    {
      print_error(filename, line_num, "Missing label after .entry directive", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }

    /* Check if the extracted label is valid (using is_label from utils.c) */
    if (is_label(entry_label) == 0)
    {
      print_error(filename, line_num, "Invalid label name in .entry directive", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }

    /* Check if there are extra arguments after the label */
    if (sscanf(p, "%*s %s", extra) == 1)
    {
      print_error(filename, line_num, "Extraneous text after .entry label", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
  }
  
  return SUCCESS;
}



/**
 * Handles instruction lines: updates the symbol table, parses operands, 
 * calculates instruction length (L), and increments IC.
 */
int handle_instruction(char *line, int line_num, const char *filename, Symbol **symbol_table, int has_label, const char *label_name)
{
  char opcode[MAX_LINE_LENGTH];
  char *src_op = NULL;/* Initialize to NULL to avoid garbage values */
  char *des_op = NULL;/* Initialize to NULL to avoid garbage values */
  int L = 1; /* Every instruction takes at least one word for the opcode */
  int current_L = 1; /* Offset from IC for encoding operand words (1 = after the first instruction word) */
  int opcode_val;
  int funct_val = 0;
  int src_mode = 0;
  int des_mode = 0;
  int val;
  int reg_num;
  Word first_word = 0;/* The binary word we are building  */
  

  
/* If a label is present, add it to the symbol table as a CODE symbol */
  if ( has_label == 1)
  {
    if (add_symbol (symbol_table, label_name, IC, 1, 0, 0) == NULL)
      return SYNTAX_ERROR;
  }
  
  /* Extract the first word (opcode) from the line */
  if (sscanf(line, "%s", opcode) != 1)
    {
      print_error(filename, line_num, "Missing opcode" , SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
  
  /* Convert opcode name to numeric value and validate it */
  opcode_val = get_opcode(opcode, line_num, filename);
  if (opcode_val == -1)
      return SYNTAX_ERROR;
      
  /*Get the funct value for the instruction */
  funct_val = get_funct(opcode);   
      
 /* Locate operands after the opcode and split them using strtok */
  strtok(line, " \t\n");
  src_op = strtok(NULL, " \t\n,");
  des_op = strtok(NULL, " \t\n,");

  if (src_op != NULL && des_op != NULL && strtok(NULL, " \t\n,") != NULL)
  {
    print_error(filename, line_num, "Too many operands for instruction", SYNTAX_ERROR);
    return SYNTAX_ERROR;
  }

  if (src_op != NULL && des_op != NULL)
  {
    /* Case 1: Two operands found (Source and Destination) */
    src_mode = get_addressing_mode(src_op);
    des_mode = get_addressing_mode(des_op);
  }
  else if (src_op != NULL)
  {
    /* Case 2: Only one operand found.
       In our assembly, a single operand is ALWAYS the destination. */
    des_op = src_op;
    src_op = NULL;
    des_mode = get_addressing_mode(des_op);
    src_mode = 0; /* No source operand for this group */
  }

  /* Validate that the number of operands matches what this instruction expects */
  {
    int expected = get_expected_operands(opcode_val);
    int actual   = (src_op != NULL ? 1 : 0) + (des_op != NULL ? 1 : 0);

    if (actual != expected)
    {
      print_error(filename, line_num, "Wrong number of operands for instruction", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
  }

  /* Relative addressing is never legal as a source operand */
  if (src_op != NULL && src_mode == RELATIVE)
  {
    print_error(filename, line_num, "Relative addressing is not allowed as a source operand", SYNTAX_ERROR);
    return SYNTAX_ERROR;
  }


  /* Immediate(#val) as destination is only legal for cmp and prn */
  if (des_op != NULL && des_mode == IMMEDIATE)
  {
    if (strcmp(opcode, "cmp") != 0 && strcmp(opcode, "prn") != 0)
    {
      print_error(filename, line_num, "Immediate addressing is not allowed as destination", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
  }

  /* Relative(%label) as destination is only legal for jmp, bne, jsr */
  if (des_op != NULL && des_mode == RELATIVE)
  {
    if (strcmp(opcode, "jmp") != 0 && strcmp(opcode, "bne") != 0 && strcmp(opcode, "jsr") != 0)
    {
      print_error(filename, line_num, "Relative addressing is not allowed as destination for this instruction", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
  }

  /* jmp, bne, jsr only accept direct (mode 1) or relative (mode 2) as destination */
  if (des_op != NULL &&
      (strcmp(opcode, "jmp") == 0 || strcmp(opcode, "bne") == 0 || strcmp(opcode, "jsr") == 0))
  {
    if (des_mode != DIRECT && des_mode != RELATIVE)
    {
      print_error(filename, line_num, "jmp/bne/jsr only allow direct or relative addressing as destination", SYNTAX_ERROR);
      return SYNTAX_ERROR;
    }
  }

  /* lea must have a label (Direct addressing) as source, nothing else */
  if (src_op != NULL && strcmp(opcode, "lea") == 0 && src_mode != DIRECT)
  {
    print_error(filename, line_num, "lea requires a label (Direct addressing) as source", SYNTAX_ERROR);
    return SYNTAX_ERROR;
  }
  
    
   /* Calculate instruction length (L) */ 
   L = calculate_L(opcode_val, src_op, des_op);
      
      
  /* Build the first word using Bitwise OR and Shift*/
  /* Bits 8-11: Opcode, 4-7: Funct, 2-3: Source mode, 0-1: Destination mode */
  first_word |= (opcode_val << 8);
  first_word |= (funct_val << 4);
  first_word |= (src_mode << 2);
  first_word |= (des_mode << 0);

  /* Store the first word in the memory image */
  code_image[IC] = first_word;  
   
   /* First word is always A */
   are_image[IC] = ABSOLUTE; 
  
  /* Handle Source Operand - encoded in the next memory word (IC + 1) */
    if (src_op != NULL)
    {
      if (src_mode == IMMEDIATE)
      {
        /* Encode the immediate numeric value into the memory word */
        val = atoi(src_op + 1);
        code_image[IC + current_L] = (Word)(val & WORD_MASK);
        are_image[IC + current_L] = ABSOLUTE;
      } 
      else if (src_mode == REGISTER)
      {
        /* Encode register as a bitmask: bit N is ON for register rN */
        reg_num = src_op[1] - '0';
        code_image[IC + current_L] = (Word)(1 << reg_num);
        are_image[IC + current_L] = ABSOLUTE;
      }
      /* Labels (DIRECT/RELATIVE) are handled in Pass 2 */
      current_L++; 
    }

    /* Handle Destination Operand - encoded in the next available word */
    if (des_op != NULL)
    {
      if (des_mode == IMMEDIATE) 
      {
        /* Encode the immediate numeric value into the memory word */
        val = atoi(des_op + 1);
        code_image[IC + current_L] = (Word)(val & WORD_MASK);
        are_image[IC + current_L] = ABSOLUTE;
      } 
      else if (des_mode == REGISTER) 
      {
        /* Encode register as a bitmask: bit N is ON for register rN */
        reg_num = des_op[1] - '0';
        code_image[IC + current_L] = (Word)(1 << reg_num);
        are_image[IC + current_L] = ABSOLUTE;
      }
    }
  
   
  /* Update the global Instruction Counter and return success */ 
  IC += L;
  return SUCCESS;
}




