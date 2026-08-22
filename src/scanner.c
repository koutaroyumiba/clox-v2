#include <stdio.h>
#include <string.h>

#include "common.h"
#include "scanner.h"

/**
 * const char *start;		- beginning of the current token
 * const char *current; - current character being looked at
 * int line;						- line number (for err)
 */
typedef struct {
  const char *start;
  const char *current;
  int line;
} Scanner;

Scanner scanner;

void initScanner(const char *source) {
  scanner.start = source;
  scanner.current = source;
  scanner.line = 1;
}
