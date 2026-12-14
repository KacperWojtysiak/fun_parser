
#ifndef LEXER_H
#define LEXER_H

#include <stddef.h>

typedef enum {
  TOKEN_TYPE,
  TOKEN_QUALIFIER,
  TOKEN_STORAGE_CLASS,
  TOKEN_IDENTIFIER,
  TOKEN_PUNCTUATOR,
  TOKEN_EOF
} TokenType;

typedef struct {
  TokenType type;
  const char *start;
  size_t length;
  size_t line;
} Token;

typedef struct {
  const char *source;
  size_t position;
  size_t line;
} Lexer;

void lexer_init(Lexer *lexer, const char *source);
Token lexer_next_token(Lexer *lexer);

#endif
