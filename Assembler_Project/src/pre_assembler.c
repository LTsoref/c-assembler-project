#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "macro_table.h"
#include "utils.h"
#include "errors.h"
#include "globals.h"







/**
 * Executes the pre-assembler stage (Macro expansion).
 * Creates a .am file from the source .as file.
 * @param f The base filename without extension.
 */
void pre_assembler(const char *f)
{
  FILE *source_fp, *output_fp;
  char line[MAX_LINE_LENGTH];
  char source_name[MAX_FILENAME_LENGTH];
  char output_name[MAX_FILENAME_LENGTH];
  char macro_name[MAX_LINE_LENGTH]; /* Buffer to store the extracted macro name */
  Macro *current_macro = NULL; /* Points to the macro currently being recorded, NULL if not recording */
  Macro *macro_table = NULL; /* The head of the macro list */
  Macro *found = NULL; /* Temporary pointer for searching */
  char *after;
  char first_word[MAX_LINE_LENGTH];
  static Macro dummy;/* Persistent safe-target for invalid macro definitions */
  
  sprintf(source_name, "%s.as", f);
  sprintf(output_name, "%s.am", f);
  
  source_fp = fopen(source_name, "r");
  if (source_fp == NULL)
  {
    print_error(source_name, 0, "Could not open source file", FILE_NOT_FOUND);
    return;
  }
   
  output_fp = fopen(output_name, "w");
  if (output_fp == NULL)
  {
    print_error(output_name, 0, "Could not create output file", FILE_NOT_FOUND);
    fclose(source_fp);
    return;
  }
  
  
  while (fgets(line, MAX_LINE_LENGTH, source_fp) != NULL) 
  {
  
    clean_line(line);
  
    /* Skip empty lines or comments to keep .am file clean */
    if (is_comment_or_empty(line))
      continue;
          
    if (current_macro != NULL)
    {
      /* Check if line is "mcroend", with optional spaces after it.
       * If extra non-whitespace text follows "mcroend" — that is a syntax error. */
      if (strncmp(line, "mcroend", 7) == 0)
      {
        after = line + 7;
        while (*after == ' ' || *after == '\t') 
          after++;
        if (*after != '\0')
          print_warning(source_name, 0, "Extraneous text after mcroend (ignored)");
        current_macro = NULL;
      }
      
      else  /* Append line to current macro content */
        append_macro_content(current_macro, line);
    }
    
    /* Check if the line starts with "mcro"*/
    else if (strncmp(line, "mcro", MACRO_LENGTH) == 0 && (line[MACRO_LENGTH] == ' ' || line[MACRO_LENGTH] == '\t'))
    {
    
      /* Extract the macro name from the line */
      if (sscanf(line, "mcro %s", macro_name) != 1)
      {
        print_error(source_name, 0, "Missing macro name after 'mcro'", SYNTAX_ERROR);
        dummy.content = NULL;
        current_macro = &dummy;
        continue;
      }
      
      /* Validate macro name - must not be a reserved word or illegal identifier */
      if (is_label(macro_name) == 0) 
      {
        print_error(source_name, 0, "Invalid macro name (reserved word or illegal name)", SYNTAX_ERROR);
        dummy.content = NULL;
        current_macro = &dummy;
        continue;
      }
        
      /* Add new macro to table and set it as the current recording macro */
      current_macro = add_macro (&macro_table, macro_name);
    }
     else 
     {
        /* Check if the first word is a known macro name from our table.
         * If the line starts with a label (word ending in ':'), skip it first. */
        sscanf(line, "%s", first_word);
        if (first_word[strlen(first_word) - 1] == ':')
          sscanf(line, "%*s %s", first_word); /* skip label, get next word */
        found = find_macro(macro_table, first_word);
        
        if (found != NULL && found->content != NULL)
          /* If it's a macro, write its full stored content to the output file */
          fputs(found->content, output_fp);
        else
        {
          /* Regular line: write it as is to the .am file */
          fputs(line, output_fp); 
          fputs("\n", output_fp);
        }
    
     }
  
  }
  
  free_macro_table(macro_table); 
  fclose(source_fp);
  fclose(output_fp);
}
