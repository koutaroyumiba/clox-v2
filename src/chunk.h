#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"
#include "value.h"

typedef enum {
  OP_CONSTANT,
  OP_RETURN,
} OpCode;

/**This is just a dynamic array
 *
 * int count;
 * int capacity;
 * uint8_t *code;
 * int *lines;
 * ValueArray constants;
 */
typedef struct {
  int count;
  int capacity;
  uint8_t *code;
  int *lines;
  ValueArray constants;
} Chunk;

/**
 * @param {chunk} chunk that we want to initialise
 * @return {void}
 */
void initChunk(Chunk *chunk);
/**
 * @param {chunk} chunk that we want to free
 * @return {void}
 */
void freeChunk(Chunk *chunk);
/**
 * @param {chunk} pointer to the chunk we are writing a byte to
 * @param {byte} byte to be written
 * @param {line} source line the byte came from
 * @return {void}
 */
void writeChunk(Chunk *chunk, uint8_t byte, int line);
/**
 * @param {chunk} pointer to the chunk we are adding the value to
 * @param {value} value to be added
 * @return {int} index of the appended constant
 */
int addConstant(Chunk *chunk, Value value);

#endif
