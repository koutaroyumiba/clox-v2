#include "test.h"

int testsRun = 0;
int testsFailed = 0;

int main(void) {
  printf("== starting tests ==\n");

  testValue();
  testChunk();
  testLines();
  testLineRun();
  testConstantLong();
  testConstantLongRoundtrip();
  testStack();
  testStackReset();
  testStackInterleaved();
  testBinaryAdd();
  testBinarySubtract();
  testBinaryMultiply();
  testBinaryDivide();
  testBinaryStackEffect();
  testBinaryNested();
  testBinaryConstantLong();

  printf("%d/%d passed\n", testsRun - testsFailed, testsRun);

  // nonzero exit so CI / make notices failures
  return testsFailed != 0;
}
