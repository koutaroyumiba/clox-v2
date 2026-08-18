#include "chunk.h"
#include "test.h"

void testLines(void) {
  int currentLine = 1;
  Chunk chunk;

  initChunk(&chunk);
  CHECK(chunk.lines == NULL);

  // lines array grows alongside code
  writeChunk(&chunk, OP_RETURN, currentLine++);
  CHECK(chunk.lines != NULL);
  CHECK(chunk.lineCount == 1);

  // every byte of an instruction carries its own line
  int constant = addConstant(&chunk, 1.2);
  writeChunk(&chunk, OP_CONSTANT, currentLine);
  writeChunk(&chunk, (uint8_t)constant, currentLine++);
  CHECK(chunk.lineCount == 2);
  CHECK(getLine(&chunk, 0) == 1);
  CHECK(getLine(&chunk, 2) == 2);

  // survive a reallocation: fill past the initial capacity of 8
  int oldCapacity = chunk.lineCapacity;
  for (int i = chunk.lineCount; i <= oldCapacity + 1; i++) {
    writeChunk(&chunk, OP_RETURN, i);
  }
  CHECK(chunk.lineCapacity > oldCapacity);
  CHECK(chunk.lineCount == oldCapacity + 1);

  // old entries preserved across the grow
  CHECK(getLine(&chunk, 0) == 1);
  CHECK(getLine(&chunk, 1) == 2);
  CHECK(getLine(&chunk, 2) == 2);
  // and the entries written after it
  for (int i = 4; i < chunk.lineCount; i++) {
    CHECK(getLine(&chunk, i + 1) == i);
  }

  freeChunk(&chunk);
  CHECK(chunk.lines == NULL);
}
