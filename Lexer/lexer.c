#include "lexer.h"

#include <ctype.h>
#include <string.h>

static char peek(const Lexer *lexer) { return lexer->source[lexer->position]; }

static char advance(Lexer *lexer) {
  char c = peek(lexer);

  if (c != '\0') {
    lexer->position++;

    if (c == '\n') {
      lexer->line++;
    }
  }

  return c;
}

static void skip_ignored(Lexer *lexer) {
  while (1) {
    while (isspace((unsigned char)peek(lexer))) {
      advance(lexer);
    }

    /* Single-line comment */
    if (peek(lexer) == '/' && lexer->source[lexer->position + 1] == '/') {

      while (peek(lexer) != '\0' && peek(lexer) != '\n') {
        advance(lexer);
      }
    }
    /* Multi-line comment */
    else if (peek(lexer) == '/' && lexer->source[lexer->position + 1] == '*') {

      advance(lexer);
      advance(lexer);

      while (peek(lexer) != '\0') {
        if (peek(lexer) == '*' && lexer->source[lexer->position + 1] == '/') {

          advance(lexer);
          advance(lexer);
          break;
        }

        advance(lexer);
      }
    } else {
      break;
    }
  }
}

static TokenType classify_identifier(const char *start, size_t length) {
  static const char *types[] = {
      "void",   "char",     "short", "int",    "long",  "float", "double",
      "signed", "unsigned", "_Bool", "struct", "union", "enum"};

  static const char *qualifiers[] = {"const", "volatile", "restrict"};

  static const char *storage_classes[] = {"static", "extern",  "register",
                                          "auto",   "typedef", "_Thread_local"};

  for (size_t i = 0; i < sizeof(types) / sizeof(types[0]); i++) {
    if (strlen(types[i]) == length && strncmp(start, types[i], length) == 0) {
      return TOKEN_TYPE;
    }
  }

  for (size_t i = 0; i < sizeof(qualifiers) / sizeof(qualifiers[0]); i++) {
    if (strlen(qualifiers[i]) == length &&
        strncmp(start, qualifiers[i], length) == 0) {
      return TOKEN_QUALIFIER;
    }
  }

  for (size_t i = 0; i < sizeof(storage_classes) / sizeof(storage_classes[0]);
       i++) {
    if (strlen(storage_classes[i]) == length &&
        strncmp(start, storage_classes[i], length) == 0) {
      return TOKEN_STORAGE_CLASS;
    }
  }

  return TOKEN_IDENTIFIER;
}

static Token make_token(const Lexer *lexer, TokenType type, size_t start,
                        size_t length, size_t line) {
  return (Token){.type = type,
                 .start = lexer->source + start,
                 .length = length,
                 .line = line};
}

void lexer_init(Lexer *lexer, const char *source) {
  lexer->source = source;
  lexer->position = 0;
  lexer->line = 1;
}

Token lexer_next_token(Lexer *lexer) {
  skip_ignored(lexer);

  size_t start = lexer->position;
  size_t line = lexer->line;

  char c = peek(lexer);

  if (c == '\0') {
    return make_token(lexer, TOKEN_EOF, start, 0, line);
  }

  /* Identifier or keyword */
  if (isalpha((unsigned char)c) || c == '_') {
    while (isalnum((unsigned char)peek(lexer)) || peek(lexer) == '_') {
      advance(lexer);
    }

    size_t length = lexer->position - start;

    TokenType type = classify_identifier(lexer->source + start, length);

    return make_token(lexer, type, start, length, line);
  }

  /* Punctuator */
  advance(lexer);

  return make_token(lexer, TOKEN_PUNCTUATOR, start, 1, line);
}