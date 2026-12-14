
#include "parser.h"

#include <string.h>

static void parser_advance(Parser *parser) {
  parser->current = lexer_next_token(parser->lexer);
}

static int parser_match(Parser *parser, const char *value) {
  Token token = parser->current;

  return token.length == strlen(value) &&
         strncmp(token.start, value, token.length) == 0;
}

static int parser_expect(Parser *parser, const char *value) {
  if (!parser_match(parser, value)) {
    return 0;
  }

  parser_advance(parser);
  return 1;
}

static int parser_is_type(Parser *parser) {
  return parser->current.type == TOKEN_TYPE;
}

static int parser_is_qualifier(Parser *parser) {
  return parser->current.type == TOKEN_QUALIFIER;
}

static int parser_append(char *buffer, size_t buffer_size, const char *text,
                         size_t length) {
  size_t current_length = strlen(buffer);
  size_t separator = current_length > 0 ? 1 : 0;

  if (current_length + separator + length >= buffer_size) {
    return 0;
  }

  if (separator) {
    buffer[current_length++] = ' ';
  }

  memcpy(buffer + current_length, text, length);
  buffer[current_length + length] = '\0';

  return 1;
}

static int parser_parse_type(Parser *parser, char *buffer, size_t buffer_size) {
  buffer[0] = '\0';

  while (parser_is_type(parser) || parser_is_qualifier(parser) ||
         parser->current.type == TOKEN_STORAGE_CLASS ||
         parser_match(parser, "*")) {

    if (!parser_append(buffer, buffer_size, parser->current.start,
                       parser->current.length)) {
      return 0;
    }

    parser_advance(parser);
  }

  return buffer[0] != '\0';
}

static int parser_parse_parameter(Parser *parser, Signature *signature) {
  char parameter_type[MAX_SIGNATURE_LENGTH] = {0};

  if (!parser_parse_type(parser, parameter_type, sizeof(parameter_type))) {
    return 0;
  }

  if (!parser_append(signature->value, sizeof(signature->value), parameter_type,
                     strlen(parameter_type))) {
    return 0;
  }

  if (parser->current.type == TOKEN_IDENTIFIER) {
    if (!parser_append(signature->value, sizeof(signature->value),
                       parser->current.start, parser->current.length)) {
      return 0;
    }

    parser_advance(parser);
  }

  return 1;
}

static int parser_parse_parameters(Parser *parser, Signature *signature) {
  if (parser_match(parser, ")")) {
    return 1;
  }

  if (parser_match(parser, "void")) {
    if (!parser_append(signature->value, sizeof(signature->value), "void", 4)) {
      return 0;
    }

    parser_advance(parser);
    return parser_expect(parser, ")");
  }

  while (1) {
    if (!parser_parse_parameter(parser, signature)) {
      return 0;
    }

    if (parser_expect(parser, ")")) {
      return 1;
    }

    if (!parser_expect(parser, ",")) {
      return 0;
    }

    if (!parser_append(signature->value, sizeof(signature->value), ",", 1)) {
      return 0;
    }
  }
}

void parser_init(Parser *parser, Lexer *lexer) {
  parser->lexer = lexer;
  parser_advance(parser);
}

int parser_parse_signature(Parser *parser, Signature *signature) {
  char return_type[MAX_SIGNATURE_LENGTH] = {0};

  signature->value[0] = '\0';

  if (!parser_parse_type(parser, return_type, sizeof(return_type))) {
    return 0;
  }

  if (parser->current.type != TOKEN_IDENTIFIER) {
    return 0;
  }

  if (!parser_append(signature->value, sizeof(signature->value), return_type,
                     strlen(return_type))) {
    return 0;
  }

  if (!parser_append(signature->value, sizeof(signature->value),
                     parser->current.start, parser->current.length)) {
    return 0;
  }

  parser_advance(parser);

  if (!parser_expect(parser, "(")) {
    return 0;
  }

  if (!parser_append(signature->value, sizeof(signature->value), "(", 1)) {
    return 0;
  }

  if (!parser_parse_parameters(parser, signature)) {
    return 0;
  }

  return parser_append(signature->value, sizeof(signature->value), ")", 1);
}
