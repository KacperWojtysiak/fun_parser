#ifndef PARSER_H
#define PARSER_H

#include "../Lexer/lexer.h"

#define MAX_SIGNATURE_LENGTH 512

typedef struct {
  char value[MAX_SIGNATURE_LENGTH];
} Signature;

typedef struct {
  Lexer *lexer;
  Token current;
} Parser;

void parser_init(Parser *parser, Lexer *lexer);
int parser_parse_signature(Parser *parser, Signature *signature);

#endif