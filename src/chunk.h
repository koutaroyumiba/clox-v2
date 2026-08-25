#ifndef clox_chunk_h
#define clox_chunk_h

#include "common.h"
#include "value.h"

#define UINT24_MAX 0xFFFFFFu

typedef enum {
  OP_CONSTANT,
  OP_CONSTANT_LONG,
  OP_NEGATE,
  OP_ADD,
  OP_SUBTRACT,
  OP_MULTIPLY,
  OP_DIVIDE,
  OP_RETURN,
} OpCode;

/**
 * int line;	(line number)
 * int count;	(no. of instructions on this line)
 */
typedef struct {
  int line;
  int count;
} LineInfo;

/**
 * int count;
 * int capacity;
 * uint8_t *code;
 * int lineCount;
 * int lineCapacity;
 * LineInfo *lines;
 * ValueArray constants;
 */
typedef struct {
  int count;
  int capacity;
  uint8_t *code;
  int lineCount;
  int lineCapacity;
  LineInfo *lines;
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
 * @param {int} value to be added
 * @param {line} source line the value came from
 * @return {int} index of the appended constant
 */
int writeConstant(Chunk *chunk, Value value, int line);
/**
 * @param {chunk} pointer to the chunk we are adding the value to
 * @param {value} value to be added
 * @return {int} index of the appended constant
 */
int addConstant(Chunk *chunk, Value value);

/**
 * This function will return -1 if the line number is not found
 *
 * @param {chunk} chunk that contains the instruction
 * @param {index} index of the instruction
 * @return {int} line number for that instruction
 */
int getLine(Chunk *chunk, int index);

#endif
