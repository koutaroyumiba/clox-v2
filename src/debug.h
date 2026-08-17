#ifndef clox_debug_h
#define clox_debug_h

#include "chunk.h"

/**
 * @param {chunk} pointer to the chunk we want to disassemble
 * @param {name} name of the chunk
 * @return {void}
 */
void disassembleChunk(Chunk *chunk, const char *name);
/**
 * @param {chunk} pointer to the chunk we want to disassemble
 * @param {offset} instruction offset
 * @return {int} offset for the next instruction
 */
int disassembleInstruction(Chunk *chunk, int offset);

#endif
