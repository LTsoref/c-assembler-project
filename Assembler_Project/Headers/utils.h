#ifndef UTILS_H
#define UTILS_H

#include <stdio.h>



/*Removes leading and trailing whitespace characters from a string*/
void clean_line(char *line);


/**
 * Validates if a given string follows the rules of a legal label.
 * @return 1 if valid, 0 otherwise.
 */
int is_label(char *label);

/**
 * Check's if the line is a comment
 * @return 1 if the line is a comment, 0 otherwise.
 */
int is_comment_or_empty(char *line);



/**
 * Determines the addressing mode of a given operand.
 * @param op The operand string (e.g., "#5", "LABEL", "r3", "%TARGET").
 * @return The corresponding addressing mode integer: 
 * 0 (Immediate), 1 (Direct), 2 (Relative), or 3 (Register).
 */
int get_addressing_mode(char *op);


/**
 * Maps an instruction's name to its specific funct value.
 * Used for instructions that share the same opcode to differentiate the operation.
 * @param opcode The name of the instruction (e.g., "add", "sub").
 * @return The funct value as defined in the machine's specification.
 */
int get_funct(char *opcode);




/**
 * Maps a string representation of an opcode to its corresponding numeric value.
 * Includes parameters for error reporting if the opcode is invalid.
 * * @param opcode The string containing the opcode name.
 * @param line_num The current line number in the source file.
 * @param filename The name of the file being processed.
 * @return The opcode_type value if valid, or -1 if the opcode is unknown.
 */
int get_opcode(char *opcode, int line_num, const char *filename);


/**
 * Checks if a given operand string represents a valid CPU register (r0-r7).
 * @param op The operand string to check.
 * @return 1 if it is a valid register, 0 otherwise.
 */
int is_register(char *op);


/**
 * Returns the expected number of operands for a given opcode value.
 * Used to validate that the correct number of operands was supplied.
 * @param opcode_val The numeric opcode value.
 * @return 0 for zero-operand instructions (rts, stop),
 *         2 for two-operand instructions (mov, cmp, add, sub, lea),
 *         1 for all single-operand instructions.
 */
int get_expected_operands(int opcode_val);


/**
 * Calculates the total number of memory words an instruction occupies.
 * @param opcode The numeric value of the instruction's opcode.
 * @param src_op The source operand string (or NULL if none).
 * @param des_op The destination operand string (or NULL if none).
 * @return The length (L) of the instruction in memory words (1, 2, or 3).
 */
int calculate_L(int opcode, char *src_op, char *des_op);



/**
 * Removes the extension from a filename (e.g., "file.as" becomes "file").
 * @param filename The original filename string.
 */
void remove_extension(char *filename);


#endif
