#include <stdio.h>

#include "common.h"
#include "compiler.h"
#include "scanner.h"

void compile(const char *source) {
  initScanner(source);
  int line = -1;
  for (;;) {
    // scan the token
    Token token = scanToken();

    // print token
    if (token.line != line) {
      printf("%4d ", token.line);
      line = token.line;
    } else {
      printf("   | ");
    }
    printf("%2d '%.*s'\n", token.type, token.length, token.start);

    // check for EOF
    if (token.type == TOKEN_EOF) {
      break;
    }
  }
}
