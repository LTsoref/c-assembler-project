/*
 * main.c
 * Entry point of the two-pass assembler.
 * Processes each source file (.as) provided as a command-line argument
 * through the pre-assembler, first pass, second pass, and output stages.
 */

#include <stdio.h>
#include <string.h>

#include "globals.h"
#include "symbol_table.h"
#include "errors.h"
#include "utils.h"
#include "pre_assembler.h"
#include "first_pass.h"
#include "second_pass.h"
#include "output.h"


/* Definition of global memory images */
Word code_image[MEMORY_SIZE];
Word data_image[MEMORY_SIZE];

/* ARE image: stores the A/R/E attribute (0=Absolute, 1=External, 2=Relocatable)
 for each word in the code image, indexed by memory address */
char are_image[MEMORY_SIZE];

/* Defining the global counters that were declared as extern in globals.h */
int IC; /* Instruction Counter */
int DC; /* Data Counter */

/**
 * Main entry point of the assembler.
 * Processes multiple source files provided as command line arguments.
 */
int main(int argc, char *argv[]) 
{
    int i;
    Symbol *symbol_table;
    ExternalUsage *ext_list;
    char base_name[MAX_FILENAME_LENGTH];
    

    /* Check if at least one filename was provided  */
  if (argc < 2)
    {
     printf("Error: Missing files. Usage: %s <file1> <file2> ...\n", argv[0]);
        return SYNTAX_ERROR;
    }

  
  
    /* Iterate through each file provided in the command line arguments  */
  for (i = 1; i < argc; i++) 
  {
    /* Initialize/Reset counters for each new file */
    IC = INITIAL_IC; 
    DC = 0;
    symbol_table = NULL;/* Ensures we start with a clean table for every file */
    memset(code_image, 0, sizeof(code_image)); 
    memset(data_image, 0, sizeof(data_image));
    memset(are_image, 0, sizeof(are_image));


    printf("\n--- Processing file: %s ---\n", argv[i]);


    reset_error_flag(); /* Reset flag for the new file */
    
    /* Step 1: Pre-assembler - expand macros and produce the .am file */
    pre_assembler(argv[i]);
    if (has_error()) 
    {
      printf("Skipping to next file due to pre-assembler errors.\n");
      continue;
    }
    
    /* Step 2: First pass - build symbol table and encode instructions */
    process_first_pass(argv[i], &symbol_table);
    if (has_error())
    {
      printf("Skipping to next file due to errors.\n");
      if (symbol_table != NULL) 
        free_symbol_table(symbol_table);
      continue;
    }
    
    
    /* Step 3: Second pass - resolve labels and complete machine code */
    process_second_pass(argv[i], symbol_table);
    if (has_error())
    {
        printf("Skipping to next file due to second-pass errors.\n");
        if (symbol_table != NULL) 
          free_symbol_table(symbol_table);
        free_ext_usage_list(); 
        continue;
    }
    else
    {
      ext_list = get_ext_usage_list();
      
      /*Remove the (.as) from the file name */
      strcpy(base_name, argv[i]);
      remove_extension(base_name);
      
      /* Step 4: Output generation - write .ob, .ent, .ext files */
      output_generator(base_name, argv[i], symbol_table, ext_list);
      printf("Assembly for file %s completed successfully. Output files generated.\n", argv[i]);
    }

 
    
    /* Clean up memory for the current file */
    if (symbol_table != NULL) 
    {
      free_symbol_table(symbol_table);
      symbol_table = NULL; 
    }
    free_ext_usage_list(); 
    
    printf("--- Finished processing file: %s ---\n", argv[i]);
  }
  
  return SUCCESS;
}
