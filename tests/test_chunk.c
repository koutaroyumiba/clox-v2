#include "chunk.h"
#include "test.h"

void testChunk(void) {
  Chunk chunk;

  initChunk(&chunk);
  CHECK(chunk.count == 0);
  CHECK(chunk.capacity == 0);
  CHECK(chunk.code == NULL);
  CHECK(chunk.constants.count == 0);

  writeChunk(&chunk, OP_RETURN);
  CHECK(chunk.count == 1);
  CHECK(chunk.capacity == 8); // GROW_CAPACITY floor
  CHECK(chunk.code[0] == OP_RETURN);

  // addConstant returns the index of what it appended
  int first = addConstant(&chunk, 3.14);
  int second = addConstant(&chunk, 2.71);
  CHECK(first == 0);
  CHECK(second == 1);
  CHECK(chunk.constants.count == 2);
  CHECK(chunk.constants.values[first] == 3.14);

  freeChunk(&chunk);
  CHECK(chunk.count == 0);
  CHECK(chunk.capacity == 0);
  CHECK(chunk.code == NULL);
  CHECK(chunk.constants.values == NULL);
}
