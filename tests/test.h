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
void testStack(void);
void testStackReset(void);
void testStackInterleaved(void);

#endif
