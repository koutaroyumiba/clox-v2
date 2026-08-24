#include <string.h>

#include "scanner.h"
#include "test.h"

// scan the next token and assert its type
static Token expect(TokenType type) {
  Token token = scanToken();
  CHECK(token.type == type);
  return token;
}

// assert a token's lexeme matches, using its start/length window into source
static void expectLexeme(Token token, const char *text) {
  CHECK(token.length == (int)strlen(text));
  CHECK(memcmp(token.start, text, token.length) == 0);
}

void testScannerSingleChars(void) {
  initScanner("(){},.-+;/*");

  expect(TOKEN_LEFT_PAREN);
  expect(TOKEN_RIGHT_PAREN);
  expect(TOKEN_LEFT_BRACE);
  expect(TOKEN_RIGHT_BRACE);
  expect(TOKEN_COMMA);
  expect(TOKEN_DOT);
  expect(TOKEN_MINUS);
  expect(TOKEN_PLUS);
  expect(TOKEN_SEMICOLON);
  expect(TOKEN_SLASH);
  expect(TOKEN_STAR);
  expect(TOKEN_EOF);

  // EOF is sticky: scanning past the end keeps returning it
  expect(TOKEN_EOF);
  expect(TOKEN_EOF);
}

void testScannerOperators(void) {
  // the one-or-two character tokens, greedy form
  initScanner("!= == <= >=");
  expect(TOKEN_BANG_EQUAL);
  expect(TOKEN_EQUAL_EQUAL);
  expect(TOKEN_LESS_EQUAL);
  expect(TOKEN_GREATER_EQUAL);
  expect(TOKEN_EOF);

  // ...and the bare form when no '=' follows
  initScanner("! = < >");
  expect(TOKEN_BANG);
  expect(TOKEN_EQUAL);
  expect(TOKEN_LESS);
  expect(TOKEN_GREATER);
  expect(TOKEN_EOF);

  // '=' at EOF must not read past the terminator
  initScanner("=");
  expect(TOKEN_EQUAL);
  expect(TOKEN_EOF);

  // no separator needed: '===' is '==' then '='
  initScanner("===");
  expect(TOKEN_EQUAL_EQUAL);
  expect(TOKEN_EQUAL);
  expect(TOKEN_EOF);
}

void testScannerWhitespace(void) {
  initScanner("  \t\r ( \t)\r\r");
  expect(TOKEN_LEFT_PAREN);
  expect(TOKEN_RIGHT_PAREN);
  expect(TOKEN_EOF);

  // whitespace only
  initScanner(" \t\r\n  ");
  Token eof = expect(TOKEN_EOF);
  CHECK(eof.line == 2);
  CHECK(eof.length == 0);

  // empty source
  initScanner("");
  eof = expect(TOKEN_EOF);
  CHECK(eof.line == 1);
}

void testScannerLines(void) {
  initScanner("+\n-\n\n*");

  CHECK(expect(TOKEN_PLUS).line == 1);
  CHECK(expect(TOKEN_MINUS).line == 2);
  // blank line counts, so the star lands on 4
  CHECK(expect(TOKEN_STAR).line == 4);
  CHECK(expect(TOKEN_EOF).line == 4);
}

void testScannerComments(void) {
  initScanner("+ // this is - ignored *\n-");
  expect(TOKEN_PLUS);
  // the comment body is skipped, and its newline still bumps the line
  CHECK(expect(TOKEN_MINUS).line == 2);
  expect(TOKEN_EOF);

  // comment running to EOF with no trailing newline
  initScanner("+ // trailing");
  expect(TOKEN_PLUS);
  expect(TOKEN_EOF);

  // a lone slash is division, not a comment
  initScanner("1 / 2");
  expect(TOKEN_NUMBER);
  expect(TOKEN_SLASH);
  expect(TOKEN_NUMBER);
  expect(TOKEN_EOF);

  // whole-line comment
  initScanner("// only a comment");
  expect(TOKEN_EOF);
}

void testScannerNumbers(void) {
  initScanner("123");
  expectLexeme(expect(TOKEN_NUMBER), "123");
  expect(TOKEN_EOF);

  initScanner("12.34");
  expectLexeme(expect(TOKEN_NUMBER), "12.34");
  expect(TOKEN_EOF);

  // a trailing dot is not part of the number
  initScanner("12.");
  expectLexeme(expect(TOKEN_NUMBER), "12");
  expect(TOKEN_DOT);
  expect(TOKEN_EOF);

  // leading dot is a dot token, then a number
  initScanner(".5");
  expect(TOKEN_DOT);
  expectLexeme(expect(TOKEN_NUMBER), "5");
  expect(TOKEN_EOF);

  // method call on a number literal: only one dot is consumed
  initScanner("1.2.3");
  expectLexeme(expect(TOKEN_NUMBER), "1.2");
  expect(TOKEN_DOT);
  expectLexeme(expect(TOKEN_NUMBER), "3");
  expect(TOKEN_EOF);
}

void testScannerStrings(void) {
  initScanner("\"hello\"");
  Token token = expect(TOKEN_STRING);
  // the lexeme keeps its quotes
  expectLexeme(token, "\"hello\"");
  expect(TOKEN_EOF);

  // empty string
  initScanner("\"\"");
  expectLexeme(expect(TOKEN_STRING), "\"\"");
  expect(TOKEN_EOF);

  // strings span lines, and the newlines are counted
  initScanner("\"a\nb\"\n+");
  token = expect(TOKEN_STRING);
  CHECK(token.line == 2);
  CHECK(token.length == 5);
  CHECK(expect(TOKEN_PLUS).line == 3);

  // comment markers inside a string are just text
  initScanner("\"// not a comment\"");
  expectLexeme(expect(TOKEN_STRING), "\"// not a comment\"");
  expect(TOKEN_EOF);
}

void testScannerErrors(void) {
  // unterminated string reports an error token holding a message,
  // not a window into the source
  initScanner("\"abc");
  Token token = expect(TOKEN_ERROR);
  expectLexeme(token, "Unterminated string.");
  CHECK(token.line == 1);

  // the line reported is where the string ended, not where it started
  initScanner("\"a\nb");
  CHECK(expect(TOKEN_ERROR).line == 2);

  initScanner("@");
  token = expect(TOKEN_ERROR);
  expectLexeme(token, "Unexpected character.");

  // scanning continues after an unexpected character
  initScanner("#+");
  expect(TOKEN_ERROR);
  expect(TOKEN_PLUS);
  expect(TOKEN_EOF);
}

void testScannerIdentifiers(void) {
  initScanner("foo _bar baz123 _ a_B_9");
  expectLexeme(expect(TOKEN_IDENTIFIER), "foo");
  expectLexeme(expect(TOKEN_IDENTIFIER), "_bar");
  expectLexeme(expect(TOKEN_IDENTIFIER), "baz123");
  expectLexeme(expect(TOKEN_IDENTIFIER), "_");
  expectLexeme(expect(TOKEN_IDENTIFIER), "a_B_9");
  expect(TOKEN_EOF);

  // an identifier cannot start with a digit: this is a number then a name
  initScanner("1abc");
  expectLexeme(expect(TOKEN_NUMBER), "1");
  expectLexeme(expect(TOKEN_IDENTIFIER), "abc");
  expect(TOKEN_EOF);
}

void testScannerKeywords(void) {
  initScanner("and class else false for fn if null or print "
              "return super this true var while");
  expect(TOKEN_AND);
  expect(TOKEN_CLASS);
  expect(TOKEN_ELSE);
  expect(TOKEN_FALSE);
  expect(TOKEN_FOR);
  expect(TOKEN_FN);
  expect(TOKEN_IF);
  expect(TOKEN_NULL);
  expect(TOKEN_OR);
  expect(TOKEN_PRINT);
  expect(TOKEN_RETURN);
  expect(TOKEN_SUPER);
  expect(TOKEN_THIS);
  expect(TOKEN_TRUE);
  expect(TOKEN_VAR);
  expect(TOKEN_WHILE);
  expect(TOKEN_EOF);
}

// the trie must not mistake a longer or shorter word for a keyword
void testScannerKeywordLookalikes(void) {
  // prefixes of keywords
  initScanner("a c e f i n o p r s t v w");
  for (int i = 0; i < 13; i++) {
    expect(TOKEN_IDENTIFIER);
  }
  expect(TOKEN_EOF);

  // keywords with extra trailing characters
  initScanner("android classy elsewhere format iffy nullable "
              "order printer returns superb thistle truest "
              "variable whiles falsey");
  for (int i = 0; i < 15; i++) {
    expect(TOKEN_IDENTIFIER);
  }
  expect(TOKEN_EOF);

  // near misses inside the branching cases: f-, t-, and the fn shortcut
  initScanner("fa fo th tr fnx");
  for (int i = 0; i < 5; i++) {
    expect(TOKEN_IDENTIFIER);
  }
  expect(TOKEN_EOF);

  // case matters
  initScanner("AND If Var");
  expect(TOKEN_IDENTIFIER);
  expect(TOKEN_IDENTIFIER);
  expect(TOKEN_IDENTIFIER);
  expect(TOKEN_EOF);
}

// a small realistic program, scanned end to end
void testScannerProgram(void) {
  initScanner("var x = 1 + 2; // sum\n"
              "if (x >= 3) { print \"big\"; }\n");

  expect(TOKEN_VAR);
  expectLexeme(expect(TOKEN_IDENTIFIER), "x");
  expect(TOKEN_EQUAL);
  expect(TOKEN_NUMBER);
  expect(TOKEN_PLUS);
  expect(TOKEN_NUMBER);
  expect(TOKEN_SEMICOLON);

  CHECK(expect(TOKEN_IF).line == 2);
  expect(TOKEN_LEFT_PAREN);
  expect(TOKEN_IDENTIFIER);
  expect(TOKEN_GREATER_EQUAL);
  expect(TOKEN_NUMBER);
  expect(TOKEN_RIGHT_PAREN);
  expect(TOKEN_LEFT_BRACE);
  expect(TOKEN_PRINT);
  expectLexeme(expect(TOKEN_STRING), "\"big\"");
  expect(TOKEN_SEMICOLON);
  expect(TOKEN_RIGHT_BRACE);
  CHECK(expect(TOKEN_EOF).line == 3);
}
