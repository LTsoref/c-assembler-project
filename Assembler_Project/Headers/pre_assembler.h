#ifndef PRE_ASSEMBLER_H
#define PRE_ASSEMBLER_H

/**
 * Executes the pre-assembler stage (Macro expansion).
 * Creates a .am file from the source .as file.
 * @param f The base filename without extension.
 */
void pre_assembler(const char *f);

#endif
