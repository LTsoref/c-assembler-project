/*
 * globals.h
 * Central header file for the assembler project.
 * Defines all shared constants, enums, structs, and global variable declarations
 * used across all modules.
 */
#ifndef GLOBALS_H
#define GLOBALS_H

#include <stdio.h>

/* --- System Constants and Constraints --- */
#define MAX_LINE_LENGTH 82     /* Maximum characters in a source line 80 chars + newline + null terminator */
#define MAX_LABEL_LENGTH 31 /* Maximum length of a symbol/label */
#define MIN_LABEL_LENGTH 1 /* Minimum number of characters in a valid label */
#define MEMORY_SIZE 4096       /* Total memory words in the imaginary computer  */
#define INITIAL_IC 100         /* Starting address for the Instruction Counter */
#define WORD_MASK        0xFFF    /* Bitmask for 12-bit word (clears bits 12 and above) */
#define MAX_FILENAME_LENGTH 100 /* Maximum characters in a file name  */
#define MACRO_LENGTH 4 /* Length of the keyword "mcro" */


/* --- Opcodes and Function Identifiers --- */

/* Opcode values for the 16 available instructions  */
typedef enum 
{
    MOV_OP = 0, CMP_OP = 1, ADD_OP = 2, SUB_OP = 2,
    LEA_OP = 4, CLR_OP = 5, NOT_OP = 5, INC_OP = 5,
    DEC_OP = 5, JMP_OP = 9, BNE_OP = 9, JSR_OP = 9,
    RED_OP = 12, PRN_OP = 13, RTS_OP = 14, STOP_OP = 15
} opcode_type;

/* Funct values for instructions sharing the same opcode  */
typedef enum 
{
    NONE_FUNCT = 0, NOT_FUNCT = 11,  
    ADD_FUNCT = 10, BNE_FUNCT = 11, 
    CLR_FUNCT = 10, INC_FUNCT = 12,                  
    JMP_FUNCT = 10, JSR_FUNCT = 12,    
    SUB_FUNCT = 11, DEC_FUNCT = 13
} funct_type;

/* --- Addressing Modes and Linking Attributes --- */

/* Addressing modes (0-3) as defined in the specification  */

typedef enum 
{
    IMMEDIATE = 0,  /* #num  - the operand IS the number itself */
    DIRECT    = 1,  /* label - the operand is a memory address (label value) */
    RELATIVE  = 2,  /* %label - distance (in words) from current word to target */
    REGISTER  = 3   /* rN   - the operand is a register (r0-r7) */
} addr_mode;

/* A.R.E field for linking and loading (Absolute, External, Relocatable)  */
typedef enum 
{
    ABSOLUTE = 0,    /* A - Absolute value */
    EXTERNAL = 1,    /* E - External reference */
    RELOCATABLE = 2  /* R - Relocatable address  */
} are_type;

/* --- Data Structures --- */

/* Node for the Macro Table (Linked List)  */
typedef struct Macro {
    char name[MAX_LABEL_LENGTH];/* Array of chars for the macro name */
    char *content;               /* Pointer to a dynamically allocated string for the code */
    struct Macro *next;         /* Pointer to the next macro in the linked list */
}Macro;

/* Node structure for the Symbol Table (linked list)  */
typedef struct Symbol
{
    char name[MAX_LABEL_LENGTH + 1]; /* Symbol name  */
    int value;                       /* Address (IC or DC value)  */
    int is_extern;                   /* Flag: 1 if the symbol is defined in another file (.extern), 0 otherwise */
    int is_entry;                    /* Flag: 1 if the symbol is exported for other files (.entry), 0 otherwise */
    int is_code;                     /* Flag: 1 if it's a code label, 0 if data label  */
    struct Symbol *next;             /* Pointer to the next node in the list  */
} Symbol;


/* Node for the External Usages list (Linked List) */
typedef struct ExternalUsage {
    char name[MAX_LABEL_LENGTH + 1]; /* Name of the external symbol */
    int address;                     /* The IC address where it was used */
    struct ExternalUsage *next;      /* Pointer to the next usage */
} ExternalUsage;


/* Each word in memory is represented by an unsigned short (16 bits), 
   but only the lower 12 bits are used. */
typedef unsigned short Word;


/* Global memory images - declaration */
extern Word code_image[MEMORY_SIZE]; 
extern Word data_image[MEMORY_SIZE];

/* A=0, E=1, R=2 for each word */
extern char are_image[MEMORY_SIZE]; 

/* Global counters - to be defined in main.c and used across modules  */
extern int IC; /* Instruction Counter  */
extern int DC; /* Data Counter  */

#endif
