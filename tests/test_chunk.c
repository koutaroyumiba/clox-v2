#include "chunk.h"
#include "test.h"

void testChunk(void) {
  Chunk chunk;

  initChunk(&chunk);
  CHECK(chunk.count == 0);
  CHECK(chunk.capacity == 0);
  CHECK(chunk.code == NULL);
  CHECK(chunk.constants.count == 0);

  // OP_RETURN check
  writeChunk(&chunk, OP_RETURN, 1);
  CHECK(chunk.count == 1);
  CHECK(chunk.capacity == 8); // GROW_CAPACITY floor
  CHECK(chunk.code[0] == OP_RETURN);

  // adding constant to the pool
  int first = addConstant(&chunk, 3.14);
  int second = addConstant(&chunk, 2.71);
  CHECK(first == 0);
  CHECK(second == 1);
  CHECK(chunk.constants.count == 2);
  CHECK(chunk.constants.values[first] == 3.14);

  // OP_CONSTANT check
  writeChunk(&chunk, OP_CONSTANT, 1);
  writeChunk(&chunk, (uint8_t)second, 1);
  CHECK(chunk.count == 3);
  CHECK(chunk.code[1] == OP_CONSTANT);
  CHECK(chunk.code[2] == second);
  CHECK(chunk.constants.values[chunk.code[2]] == 2.71);

  freeChunk(&chunk);
  CHECK(chunk.count == 0);
  CHECK(chunk.capacity == 0);
  CHECK(chunk.code == NULL);
  CHECK(chunk.constants.values == NULL);
}
