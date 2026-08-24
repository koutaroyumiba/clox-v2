#include <math.h>

#include "chunk.h"
#include "test.h"
#include "vm.h"

// vm is a global defined in vm.c; the header does not expose it, so the test
// pulls it in directly to read back the result
extern VM vm;

// OP_RETURN pops the result before returning, so the stack looks empty by the
// time interpret() hands back. pop() only moves stackTop, it does not clear the
// slot, so the value that was returned is still sitting at *vm.stackTop.
static Value lastResult(void) { return *vm.stackTop; }

static void emitConstant(Chunk *chunk, Value value) {
  int constant = addConstant(chunk, value);
  writeChunk(chunk, OP_CONSTANT, 1);
  writeChunk(chunk, constant, 1);
}

// runs `a op b` through the VM and returns what OP_RETURN produced
static Value runBinary(Value a, uint8_t op, Value b) {
  Chunk chunk;
  initChunk(&chunk);

  emitConstant(&chunk, a);
  emitConstant(&chunk, b);
  writeChunk(&chunk, op, 1);
  writeChunk(&chunk, OP_RETURN, 1);

  initVM();
  InterpretResult result = interpretChunk(&chunk);
  CHECK(result == INTERPRET_OK);
  Value value = lastResult();

  freeVM();
  freeChunk(&chunk);
  return value;
}

void testBinaryAdd(void) {
  CHECK(runBinary(1.5, OP_ADD, 2.5) == 4.0);
  CHECK(runBinary(-1.5, OP_ADD, 2.5) == 1.0);
  CHECK(runBinary(0.0, OP_ADD, 0.0) == 0.0);
  // commutative, so operand order cannot be observed here
  CHECK(runBinary(2.5, OP_ADD, 1.5) == 4.0);
}

void testBinarySubtract(void) {
  CHECK(runBinary(5.0, OP_SUBTRACT, 3.0) == 2.0);
  // order matters: the first operand pushed is the left-hand side
  CHECK(runBinary(3.0, OP_SUBTRACT, 5.0) == -2.0);
  CHECK(runBinary(-1.5, OP_SUBTRACT, -1.5) == 0.0);
}

void testBinaryMultiply(void) {
  CHECK(runBinary(3.0, OP_MULTIPLY, 4.0) == 12.0);
  CHECK(runBinary(-3.0, OP_MULTIPLY, 4.0) == -12.0);
  CHECK(runBinary(2.5, OP_MULTIPLY, 0.0) == 0.0);
  CHECK(runBinary(1.0, OP_MULTIPLY, 7.5) == 7.5);
}

void testBinaryDivide(void) {
  CHECK(runBinary(7.0, OP_DIVIDE, 2.0) == 3.5);
  // order matters: 2 / 8 is not 8 / 2
  CHECK(runBinary(2.0, OP_DIVIDE, 8.0) == 0.25);
  CHECK(runBinary(-9.0, OP_DIVIDE, 3.0) == -3.0);
  CHECK(runBinary(5.0, OP_DIVIDE, 1.0) == 5.0);

  // doubles, so dividing by zero is inf/nan rather than a trap
  CHECK(isinf(runBinary(1.0, OP_DIVIDE, 0.0)));
  CHECK(isnan(runBinary(0.0, OP_DIVIDE, 0.0)));
}

void testBinaryStackEffect(void) {
  Chunk chunk;
  initChunk(&chunk);

  emitConstant(&chunk, 1.0);
  emitConstant(&chunk, 2.0);
  emitConstant(&chunk, 3.0);
  writeChunk(&chunk, OP_ADD, 1);
  writeChunk(&chunk, OP_RETURN, 1);

  initVM();
  CHECK(interpretChunk(&chunk) == INTERPRET_OK);

  // OP_ADD consumed two of the three operands and left one result, OP_RETURN
  // popped that result, so 1.0 is still on the stack
  CHECK(lastResult() == 5.0);
  CHECK(vm.stackTop == vm.stack + 1);
  CHECK(vm.stack[0] == 1.0);

  freeVM();
  freeChunk(&chunk);
}

void testBinaryNested(void) {
  Chunk chunk;
  initChunk(&chunk);

  // (1.5 + 2.5) / 8 * 3 negated => -1.5
  emitConstant(&chunk, 1.5);
  emitConstant(&chunk, 2.5);
  writeChunk(&chunk, OP_ADD, 1);
  emitConstant(&chunk, 8.0);
  writeChunk(&chunk, OP_DIVIDE, 1);
  emitConstant(&chunk, 3.0);
  writeChunk(&chunk, OP_MULTIPLY, 1);
  writeChunk(&chunk, OP_NEGATE, 1);
  writeChunk(&chunk, OP_RETURN, 1);

  initVM();
  CHECK(interpretChunk(&chunk) == INTERPRET_OK);
  CHECK(lastResult() == -1.5);
  CHECK(vm.stackTop == vm.stack); // nothing left over

  freeVM();
  freeChunk(&chunk);
}

void testBinaryConstantLong(void) {
  Chunk chunk;
  initChunk(&chunk);

  // push past the 256 single-byte constant slots so writeConstant has to emit
  // OP_CONSTANT_LONG, then check the binary ops read those operands too
  for (int i = 0; i < 300; i++) {
    addConstant(&chunk, (Value)i);
  }
  writeConstant(&chunk, 10.0, 1);
  writeConstant(&chunk, 4.0, 1);
  writeChunk(&chunk, OP_SUBTRACT, 1);
  writeChunk(&chunk, OP_RETURN, 1);

  initVM();
  CHECK(interpretChunk(&chunk) == INTERPRET_OK);
  CHECK(lastResult() == 6.0);

  freeVM();
  freeChunk(&chunk);
}
