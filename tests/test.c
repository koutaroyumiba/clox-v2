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
  testConstantReturnIndex();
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

  testScannerSingleChars();
  testScannerOperators();
  testScannerWhitespace();
  testScannerLines();
  testScannerComments();
  testScannerNumbers();
  testScannerStrings();
  testScannerErrors();
  testScannerIdentifiers();
  testScannerKeywords();
  testScannerKeywordLookalikes();
  testScannerProgram();

  printf("%d/%d passed\n", testsRun - testsFailed, testsRun);

  // nonzero exit so CI / make notices failures
  return testsFailed != 0;
}
