#include "chunk.h"
#include "test.h"

// rebuild the 24-bit little-endian operand at code[offset]
static int readLongOperand(Chunk *chunk, int offset) {
  return (int)chunk->code[offset] | ((int)chunk->code[offset + 1] << 8) |
         ((int)chunk->code[offset + 2] << 16);
}

void testConstantLong(void) {
  Chunk chunk;
  initChunk(&chunk);

  // small pool: short form, 2 bytes. the returned index is the operand
  CHECK(writeConstant(&chunk, 1.5, 1) == 0);
  CHECK(chunk.count == 2);
  CHECK(chunk.code[0] == OP_CONSTANT);
  CHECK(chunk.code[1] == 0);
  CHECK(chunk.constants.values[chunk.code[1]] == 1.5);

  // fill up to index 255, still short form
  for (int i = 1; i < 256; i++) {
    CHECK(writeConstant(&chunk, (double)i, 1) == i);
  }
  CHECK(chunk.constants.count == 256);
  CHECK(chunk.count == 512);
  CHECK(chunk.code[510] == OP_CONSTANT);
  CHECK(chunk.code[511] == 255);

  // index 256 no longer fits in a byte: long form, 4 bytes
  int offset = chunk.count;
  CHECK(writeConstant(&chunk, 9.99, 1) == 256);
  CHECK(chunk.count == offset + 4);
  CHECK(chunk.code[offset] == OP_CONSTANT_LONG);
  CHECK(readLongOperand(&chunk, offset + 1) == 256);
  CHECK(chunk.constants.values[readLongOperand(&chunk, offset + 1)] == 9.99);

  // all four bytes belong to the same source line, and share one line block
  int lineCount = chunk.lineCount;
  offset = chunk.count;
  writeConstant(&chunk, 42.0, 7);
  CHECK(chunk.lineCount == lineCount + 1);
  CHECK(getLine(&chunk, offset) == 7);
  CHECK(getLine(&chunk, offset + 1) == 7);
  CHECK(getLine(&chunk, offset + 2) == 7);
  CHECK(getLine(&chunk, offset + 3) == 7);

  freeChunk(&chunk);
}

// every constant decodes back to the value it was written with
void testConstantLongRoundtrip(void) {
  Chunk chunk;
  initChunk(&chunk);

  const int total = 300;
  for (int i = 0; i < total; i++) {
    // the index it hands back is the one encoded in the operand below
    CHECK(writeConstant(&chunk, (double)i, i) == i);
  }
  CHECK(chunk.constants.count == total);
  // 256 short (2 bytes) + 44 long (4 bytes)
  CHECK(chunk.count == 256 * 2 + (total - 256) * 4);

  int offset = 0;
  for (int i = 0; i < total; i++) {
    uint8_t op = chunk.code[offset];
    int index;
    if (op == OP_CONSTANT) {
      CHECK(i < 256);
      index = chunk.code[offset + 1];
      offset += 2;
    } else {
      CHECK(op == OP_CONSTANT_LONG);
      CHECK(i >= 256);
      index = readLongOperand(&chunk, offset + 1);
      offset += 4;
    }
    CHECK(index == i);
    CHECK(chunk.constants.values[index] == (double)i);
  }
  CHECK(offset == chunk.count);

  freeChunk(&chunk);
}

// the returned index addresses the constant pool directly, in both forms
void testConstantReturnIndex(void) {
  Chunk chunk;
  initChunk(&chunk);

  int shortIndex = writeConstant(&chunk, 3.25, 1);
  CHECK(chunk.constants.values[shortIndex] == 3.25);
  // and it matches the operand that was emitted
  CHECK(chunk.code[1] == shortIndex);

  for (int i = 0; i < 260; i++) {
    writeConstant(&chunk, (double)i, 1);
  }

  int offset = chunk.count;
  int longIndex = writeConstant(&chunk, -7.5, 1);
  CHECK(longIndex >= 256);
  CHECK(chunk.constants.values[longIndex] == -7.5);
  CHECK(chunk.code[offset] == OP_CONSTANT_LONG);
  CHECK(readLongOperand(&chunk, offset + 1) == longIndex);

  // indices are handed out in write order, one per call
  CHECK(writeConstant(&chunk, 0.5, 1) == longIndex + 1);
  CHECK(chunk.constants.count == longIndex + 2);

  freeChunk(&chunk);
}
