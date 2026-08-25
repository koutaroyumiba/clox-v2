#ifndef clox_test_h
#define clox_test_h

#include <stdio.h>

// defined in main.c
extern int testsRun;
extern int testsFailed;

#define CHECK(cond)                                                            \
  do {                                                                         \
    testsRun++;                                                                \
    if (!(cond)) {                                                             \
      testsFailed++;                                                           \
      fprintf(stderr, "FAIL %s:%d  %s\n", __FILE__, __LINE__, #cond);          \
    }                                                                          \
  } while (0)

void testChunk(void);
void testValue(void);
void testLines(void);
void testLineRun(void);
void testConstantLong(void);
void testConstantLongRoundtrip(void);
void testConstantReturnIndex(void);
void testStack(void);
void testStackReset(void);
void testStackInterleaved(void);
void testBinaryAdd(void);
void testBinarySubtract(void);
void testBinaryMultiply(void);
void testBinaryDivide(void);
void testBinaryStackEffect(void);
void testBinaryNested(void);
void testBinaryConstantLong(void);

void testScannerSingleChars(void);
void testScannerOperators(void);
void testScannerWhitespace(void);
void testScannerLines(void);
void testScannerComments(void);
void testScannerNumbers(void);
void testScannerStrings(void);
void testScannerErrors(void);
void testScannerIdentifiers(void);
void testScannerKeywords(void);
void testScannerKeywordLookalikes(void);
void testScannerProgram(void);

#endif
