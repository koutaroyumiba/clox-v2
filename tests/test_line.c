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

  // out of range lookups
  CHECK(getLine(&chunk, -1) == -1);
  CHECK(getLine(&chunk, chunk.count) == -1);
  CHECK(getLine(&chunk, chunk.count - 1) != -1);

  freeChunk(&chunk);
  CHECK(chunk.lines == NULL);
  CHECK(chunk.lineCount == 0);
  CHECK(chunk.lineCapacity == 0);
}

// the point of the run-length encoding: repeated lines share one block
void testLineRun(void) {
  Chunk chunk;
  initChunk(&chunk);

  // 20 bytes on one line collapse to a single block
  for (int i = 0; i < 20; i++) {
    writeChunk(&chunk, OP_RETURN, 5);
  }
  CHECK(chunk.count == 20);
  CHECK(chunk.lineCount == 1);
  CHECK(chunk.lines[0].line == 5);
  CHECK(chunk.lines[0].count == 20);
  CHECK(getLine(&chunk, 0) == 5);
  CHECK(getLine(&chunk, 19) == 5);

  // a different line opens a new block
  writeChunk(&chunk, OP_RETURN, 6);
  CHECK(chunk.lineCount == 2);
  CHECK(chunk.lines[1].count == 1);
  CHECK(getLine(&chunk, 20) == 6);

  // returning to an earlier line does NOT reuse its block
  writeChunk(&chunk, OP_RETURN, 5);
  CHECK(chunk.lineCount == 3);
  CHECK(chunk.lines[2].line == 5);
  CHECK(getLine(&chunk, 21) == 5);

  // block boundaries resolve to the right side
  CHECK(getLine(&chunk, 18) == 5);
  CHECK(getLine(&chunk, 19) == 5);
  CHECK(getLine(&chunk, 20) == 6);
  CHECK(getLine(&chunk, 21) == 5);

  freeChunk(&chunk);
}
