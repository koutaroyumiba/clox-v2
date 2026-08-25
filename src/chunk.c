#include <stdlib.h>

#include "chunk.h"
#include "memory.h"

void initChunk(Chunk *chunk) {
  chunk->count = 0;
  chunk->capacity = 0;
  chunk->code = NULL;
  chunk->lineCount = 0;
  chunk->lineCapacity = 0;
  chunk->lines = NULL;
  initValueArray(&chunk->constants);
}

void freeChunk(Chunk *chunk) {
  FREE_ARRAY(uint8_t, chunk->code, chunk->capacity);
  FREE_ARRAY(LineInfo, chunk->lines, chunk->lineCapacity);
  freeValueArray(&chunk->constants);
  // reset chunk
  initChunk(chunk);
}

void writeChunk(Chunk *chunk, uint8_t byte, int line) {
  if (chunk->capacity < chunk->count + 1) {
    int oldCapacity = chunk->capacity;
    chunk->capacity = GROW_CAPACITY(oldCapacity);
    chunk->code =
        GROW_ARRAY(uint8_t, chunk->code, oldCapacity, chunk->capacity);
  }

  // conditions to require a new block
  if ((chunk->lineCount == 0) ||
      (chunk->lineCount > 0 &&
       chunk->lines[chunk->lineCount - 1].line != line)) {
    // if it doesnt fit, we need to grow the array
    if (chunk->lineCapacity < chunk->lineCount + 1) {
      int oldLineCapacity = chunk->lineCapacity;
      chunk->lineCapacity = GROW_CAPACITY(oldLineCapacity);
      chunk->lines = GROW_ARRAY(LineInfo, chunk->lines, oldLineCapacity,
                                chunk->lineCapacity);
    }

    // then we add a new entry
    LineInfo currentLine = {line, 1};
    chunk->lines[chunk->lineCount] = currentLine;
    chunk->lineCount++;
  } else {
    // we don't need a new block
    chunk->lines[chunk->lineCount - 1].count++;
  }

  chunk->code[chunk->count] = byte;
  chunk->count++;
}

int writeConstant(Chunk *chunk, Value value, int line) {
  writeValueArray(&chunk->constants, value);
  int index = chunk->constants.count - 1;

  if (index < 256) {
    writeChunk(chunk, OP_CONSTANT, line);
    writeChunk(chunk, index, line);
  } else if (index <= UINT24_MAX) {
    writeChunk(chunk, OP_CONSTANT_LONG, line);
    // split the index into 3 bytes
    // the cast will take the lowest 8 bytes
    writeChunk(chunk, (uint8_t)(index & 0xff), line);
    writeChunk(chunk, (uint8_t)((index >> 8) & 0xff), line);
    writeChunk(chunk, (uint8_t)((index >> 16) & 0xff), line);
  }

  return index;
}

int addConstant(Chunk *chunk, Value value) {
  writeValueArray(&chunk->constants, value);
  return chunk->constants.count - 1;
}

int getLine(Chunk *chunk, int index) {
  if (index < 0 || index >= chunk->count) {
    return -1;
  }

  int tempIndex = 0;
  for (int i = 0; i < chunk->lineCount; i++) {
    tempIndex += chunk->lines[i].count;
    if (index < tempIndex) {
      return chunk->lines[i].line;
    }
  }

  return -1; // not found (should be unreachable)
}
