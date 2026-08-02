#include <stdio.h>





#include "symbol_table.h"
#include "errors.h"
#include "globals.h"
#include "output.h"



/**
 * Generates the output files (.ob, .ent, .ext) for a successfully assembled source file.
 * @param f The base filename (without extension).
 * @param filename The original filename.
 * @param symbol_table Pointer to the symbol table linked list.
 * @param external_usage Pointer to the external usage linked list.
 */
void output_generator (const char *f, const char *filename, Symbol *symbol_table, ExternalUsage *external_usage)
{
  FILE *ob, *ent, *ext;
  Symbol *temp = symbol_table;
  ExternalUsage *temp_ext = external_usage;
  char output_name[MAX_FILENAME_LENGTH];
  char *are_chars = "AER"; /* 0=A, 1=E, 2=R */
  int i = 100;/* Starting memory address */
  int cmd_counter;
  int data_counter;
  int val;
  char are;
  int found_entry = 0;
  
  

  /* Create the Object (.ob) File */
  sprintf(output_name, "%s.ob", f);
  ob = fopen(output_name, "w");
  
  if (ob == NULL) 
  {
    /* Report system error using the project's error handling style */
    print_error(filename, 0, "Failed to create .ob output file", FILE_NOT_FOUND);
    return; /* Exit function since we can't proceed without the object file */
  }
  
  /* Write header: counts of instruction and data words */
  cmd_counter = IC - 100;/* Number of instruction words */
  data_counter = DC;/* Number of data words */
  

  fprintf(ob, "    %d %d\n", cmd_counter, data_counter);
  
  /* Write instruction (code) image words */
  for ( ; i < IC; i++)
  {
    val = code_image[i] & WORD_MASK;
    are = are_chars[(unsigned char)are_image[i]]; /* Look up A/R/E character from are_image */
    
    /* Format: Address(4 digits), Hex value(3 digits), A.R.E */
    fprintf(ob, "%04d %03X %c\n", i, val, are);
  }
  
  /* Process data image */
  for (i = 0; i < DC; i++)
  {
    val = data_image[i] & WORD_MASK;/* Data words are always Absolute (A) */
    fprintf (ob, "%04d %03X %c\n", IC + i, val, 'A');
  }
  
  fclose(ob);
  
  
  
  /* Create the Entries (.ent) File */
  
  /* Check if there are any entry symbols to avoid creating an empty file  */
  while (temp != NULL)
  {
    if (temp->is_entry == 1)
    {
      found_entry = 1;
      break;
    }
    temp = temp->next;
  }
  
  if (found_entry == 1)
  {
  
    sprintf(output_name, "%s.ent", f);
    ent = fopen(output_name, "w");
    
    if (ent == NULL) 
      print_error(filename, 0, "Failed to create .ent output file", FILE_NOT_FOUND);
    
    else
    {

      temp = symbol_table;
      while (temp != NULL)
      {
        if (temp->is_entry == 1)
          /* Format: Symbol name, Symbol value(4 digits) */
          fprintf (ent, "%s %04d\n", temp->name, temp->value);
        
        temp = temp->next;
      }
      
      fclose(ent);
    }
  }
  

  /* Create the Externals (.ext) File */
  
  /* Create only if external labels were actually used in the code */
  if (external_usage != NULL)
  {
  
    sprintf(output_name, "%s.ext", f);
    ext = fopen(output_name, "w");
    
    if (ext == NULL) 
      print_error(filename, 0, "Failed to create .ext output file", FILE_NOT_FOUND);
    else
    {
      while (temp_ext != NULL)
      {
        /* Format: Symbol name, Address of usage(4 digits) */
        fprintf (ext, "%s %04d\n", temp_ext->name, temp_ext->address); 
        temp_ext = temp_ext->next;
      }
      
      fclose(ext);
    }
  }
      
}
