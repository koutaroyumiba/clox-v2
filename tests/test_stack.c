#include "test.h"
#include "vm.h"

// vm is a global defined in vm.c; the header does not expose it, so the test
// pulls it in directly to inspect stackTop
extern VM vm;

void testStack(void) {
  initVM();
  CHECK(vm.stackTop == vm.stack); // empty

  push(1.5);
  CHECK(vm.stackTop == vm.stack + 1);
  CHECK(vm.stack[0] == 1.5);

  push(2.5);
  CHECK(vm.stackTop == vm.stack + 2);
  CHECK(vm.stack[1] == 2.5);

  // LIFO order
  CHECK(pop() == 2.5);
  CHECK(vm.stackTop == vm.stack + 1);
  CHECK(pop() == 1.5);
  CHECK(vm.stackTop == vm.stack);

  freeVM();
}

void testStackReset(void) {
  initVM();

  push(10.0);
  push(20.0);
  CHECK(vm.stackTop == vm.stack + 2);

  // initVM resets the stack without needing the values popped
  initVM();
  CHECK(vm.stackTop == vm.stack);

  // push/pop still behaves after a reset
  push(42.0);
  CHECK(pop() == 42.0);
  CHECK(vm.stackTop == vm.stack);

  freeVM();
}

void testStackInterleaved(void) {
  initVM();

  push(1.0);
  push(2.0);
  CHECK(pop() == 2.0);
  push(3.0);
  push(4.0);
  CHECK(pop() == 4.0);
  CHECK(pop() == 3.0);
  CHECK(pop() == 1.0);
  CHECK(vm.stackTop == vm.stack);

  // negative and fractional values survive a roundtrip
  push(-0.25);
  CHECK(pop() == -0.25);

  freeVM();
}
