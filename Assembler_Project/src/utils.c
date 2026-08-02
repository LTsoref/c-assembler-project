#include <stdio.h>
#include <ctype.h>
#include <string.h>

#include "errors.h"
#include "utils.h"
#include "globals.h"


/* Reserved words that cannot be used as label names (instruction names, register names, directives) */
static const char *reserved_words[] = {
    "mov", "cmp", "add", "sub", "lea", "clr", "not", "inc", "dec",
    "jmp", "bne", "red", "prn", "jsr", "rts", "stop",
    "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
    ".data", ".string", ".entry", ".extern", NULL
};



/*Removes leading and trailing whitespace characters from a string*/
void clean_line(char *line)
{
  int len;
  char *p = line;
  
  if (line == NULL || *line == '\0')
    return;
  
  /*clean from end*/
  len = strlen(line);
  while(len > 0 && isspace((unsigned char)line[len-1]))
    len--;
    
  /* Place the null terminator after the last real character */  
  line[len] = '\0';
  
  /*clean from start*/
  while (*p && isspace((unsigned char)*p)) 
    p++;

  if (p != line)
    memmove(line, p, strlen(p) + 1); /* Shift cleaned content to the start of the buffer */
}
  
/**
 * Validates if a given string follows the rules of a legal label.
 * @return 1 if valid, 0 otherwise.
 */
int is_label(char *label)
{
  int i, len;
  len = strlen(label);
  
  /*Check length (usually 1-31 characters) */
  if ( len > MAX_LABEL_LENGTH || len < MIN_LABEL_LENGTH)
    return 0;
  
  /*First character must be a letter (not a digit) */
  if (!isalpha(*label))
    return 0;
    
  /*All characters must be alphanumeric (letters or digits) */
  for (i = 1 ; i < len; i++)
  {
    if(!isdigit(label[i]) && !isalpha(label[i]))
      return 0;
  }
  
  /*Check if the label is a reserved word */
  for (i = 0 ; reserved_words[i] != NULL ; i++)
  {
    /* strcmp returns 0 if the strings are identical */
    if (strcmp(label,reserved_words[i]) == 0)
      return 0;
  }
  return 1;                                                  
}

/**
 * Check's if the line is a comment
 * @return 1 if the line is a comment, 0 otherwise.
 */
int is_comment_or_empty(char *line)
{
    while (*line == ' ' || *line == '\t')
      line++; 
    return (*line == ';' || *line == '\n' || *line == '\0' || *line == '\r');
}


/**
 * Determines the addressing mode of a given operand.
 * @param op The operand string (e.g., "#5", "LABEL", "r3", "%TARGET").
 * @return The corresponding addressing mode integer: 
 * 0 (Immediate), 1 (Direct), 2 (Relative), or 3 (Register).
 */
int get_addressing_mode(char *op)
{
    /* If no operand exists, return default/error code 0 */
    if (op == NULL || *op == '\0')
      return 0; 
     
    /* Mode 0: Immediate addressing - operand starts with '#' */ 
    if (*op == '#')
      return IMMEDIATE;  
    
    /* Mode 2: Relative addressing - operand starts with '%' */
    if (*op == '%') 
      return RELATIVE;   
    
    /* Mode 3: Register direct addressing - operand is a valid register r0-r7 */
    if (is_register(op))
      return REGISTER; 

    /* Mode 1: Direct addressing - operand is a symbol/label name */  
    return DIRECT; /* Mode 1 (Label) */
}


/**
 * Maps an instruction's name to its specific funct value.
 * Used for instructions that share the same opcode (opcodes 2, 5, 9) to differentiate the operation.
 * @param opcode The name of the instruction (e.g., "add", "sub").
 * @return The funct value as defined in the machine's specification.
 */
int get_funct(char *opcode)
{
  /* Funct 10: Used for add, clr, and jmp */
  if (strcmp(opcode, "add") == 0 || strcmp(opcode, "clr") == 0 || strcmp(opcode, "jmp") == 0)
    return ADD_FUNCT; /* ADD_FUNCT = CLR_FUNCT = JMP_FUNCT = 10 */
    
  /* Funct 11: Used for sub, not, and bne */
  if (strcmp(opcode, "sub") == 0 || strcmp(opcode, "not") == 0 || strcmp(opcode, "bne") == 0)
    return SUB_FUNCT; /* SUB_FUNCT = NOT_FUNCT = BNE_FUNCT = 11 */
    
  /* Funct 12: Used for inc and jsr */  
  if (strcmp(opcode, "inc") == 0 || strcmp(opcode, "jsr") == 0)
    return INC_FUNCT; /* INC_FUNCT = JSR_FUNCT = 12 */
  
  /* Funct 13: Used for dec */
  if (strcmp(opcode, "dec") == 0)
    return DEC_FUNCT; /* DEC_FUNCT = 13 */
    
  /* Instructions with unique opcodes have no funct */
  return NONE_FUNCT; 
}




/**
 * Maps a string representation of an opcode to its corresponding numeric value.
 * Includes parameters for error reporting if the opcode is invalid.
 * * @param opcode The string containing the opcode name.
 * @param line_num The current line number in the source file.
 * @param filename The name of the file being processed.
 * @return The opcode_type value if valid, or -1 if the opcode is unknown.
 */
int get_opcode(char *opcode, int line_num, const char *filename)
{

  /* Group 1: Two operands instructions */
  if (strcmp(opcode, "mov") == 0)
    return MOV_OP;
   
  if (strcmp(opcode, "cmp") == 0)
    return CMP_OP; 
   
  if (strcmp(opcode, "add") == 0 || strcmp(opcode, "sub") == 0)
    return ADD_OP;
    
  if (strcmp(opcode, "lea") == 0)
    return LEA_OP;
   
   
  /* Group 2: One operand instructions */
  if (strcmp(opcode, "clr") == 0 || strcmp(opcode, "not") == 0 || strcmp(opcode, "inc") == 0 || strcmp(opcode, "dec") == 0)
    return CLR_OP;
    
  if (strcmp(opcode, "jmp") == 0 || strcmp(opcode, "bne") == 0 || strcmp(opcode, "jsr") == 0)
    return JMP_OP;
    
  if (strcmp(opcode, "red") == 0)
    return RED_OP;
    
  if (strcmp(opcode, "prn") == 0)
    return PRN_OP;
  
  
  /* Group 3: Zero operands instructions */
  if (strcmp(opcode, "rts") == 0)
    return RTS_OP;
    
  if (strcmp(opcode, "stop") == 0)
    return STOP_OP;
    
  /* If no match is found, report error and return -1 to signal failure */
  print_error(filename, line_num, "Invalid opcode name", INVALID_OPCODE);
  return -1;
}

/**
 * Checks if a given operand string represents a valid CPU register (r0-r7).
 * @param op The operand string to check.
 * @return 1 if it is a valid register, 0 otherwise.
 */
int is_register(char *op)
{
  /* If it's NULL, it's NOT a register */
  if (op == NULL)
    return 0;
  /* If it's not 2 chars, it's NOT a register */
  if (strlen(op) != 2)
    return 0;
  /* If it does not start with 'r', it's NOT a register */
  if (op[0] != 'r')
    return 0;
  
  /* If it does not starts with 'r' or the second char is below '0' or above '7', it's a invalid register */
  if (!isdigit(op[1]) || op[1] < '0' || op[1] > '7')
    return 0;

  /* In any other case, it's a register */
  return 1;
}


/**
 * Returns the expected number of operands for a given opcode value.
 * Used to validate that the correct number of operands was supplied.
 * @param opcode_val The numeric opcode value.
 * @return 0 for zero-operand instructions (rts, stop),
 *         2 for two-operand instructions (mov, cmp, add, sub, lea),
 *         1 for all single-operand instructions.
 */
int get_expected_operands(int opcode_val)
{
    /* Zero-operand instructions */
    if (opcode_val == RTS_OP || opcode_val == STOP_OP)
      return 0;

    /* Two-operand instructions */
    if (opcode_val == MOV_OP || opcode_val == CMP_OP || opcode_val == ADD_OP || opcode_val == LEA_OP)
      return 2;

    /* All remaining instructions take exactly one operand */
    return 1;
}


/**
 * Calculates the total number of memory words an instruction occupies.
 * @param opcode The numeric value of the instruction's opcode.
 * @param src_op The source operand string (or NULL if none).
 * @param des_op The destination operand string (or NULL if none).
 * @return The length (L) of the instruction in memory words (1, 2, or 3).
 */
int calculate_L(int opcode, char *src_op, char *des_op)
{
  /* All instructions occupy at least one word for the opcode and funct */
  int L = 1; 
  
  /* If a source operand exists, it typically requires an additional memory word */
  if (src_op != NULL) 
      L++;
      
  /* If a destination operand exists, it requires one additional memory word */
  if (des_op != NULL) 
    L++;
  
  
  return L;
}



/**
 * Removes the extension from a filename (e.g., "file.as" becomes "file").
 * @param filename The original filename string.
 */
void remove_extension(char *filename)
{
    char *dot = strrchr(filename, '.'); /* Find the last occurrence of '.' */
    if (dot != NULL) 
      *dot = '\0'; /* Terminate the string at the dot */
}
