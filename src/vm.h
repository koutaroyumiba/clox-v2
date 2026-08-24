#ifndef clox_vm_h
#define clox_vm_h

#include "chunk.h"
#include "value.h"

#define STACK_MAX 256

/**
 * Chunk *chunk; chunk
 * uint8_t *ip; instruction pointer
 * Value stack[STACK_MAX]; stack of values
 * Value *stackTop; points to the top of the stack + 1 (0 = empty stack)
 */
typedef struct {
  Chunk *chunk;
  uint8_t *ip;
  Value stack[STACK_MAX];
  Value *stackTop;
} VM;

typedef enum {
  INTERPRET_OK,
  INTERPRET_COMPILE_ERROR,
  INTERPRET_RUNTIME_ERROR,
} InterpretResult;

void initVM();
void freeVM();

// for the stacks
void push(Value value);
Value pop();

InterpretResult interpret(const char *source);

// runs an already-built chunk; interpret() will route through this once the
// compiler emits bytecode
InterpretResult interpretChunk(Chunk *chunk);

#endif
