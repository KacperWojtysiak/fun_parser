
#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"
#include "parser.h"
#include "printer.h"

#define INPUT_FILE "input.c"

int main(void) {
  FILE *file = fopen(INPUT_FILE, "r");

  if (file == NULL) {
    perror("Failed to open input.c");
    return EXIT_FAILURE;
  }

  if (fseek(file, 0, SEEK_END) != 0) {
    perror("fseek");
    fclose(file);
    return EXIT_FAILURE;
  }

  long file_size = ftell(file);

  if (file_size < 0 || fseek(file, 0, SEEK_SET) != 0) {
    perror("Failed to determine file size");
    fclose(file);
    return EXIT_FAILURE;
  }

  char *source = malloc((size_t)file_size + 1);

  if (source == NULL) {
    perror("malloc");
    fclose(file);
    return EXIT_FAILURE;
  }

  size_t bytes_read = fread(source, 1, (size_t)file_size, file);
  source[bytes_read] = '\0';

  fclose(file);

  Lexer lexer;
  Parser parser;

  lexer_init(&lexer, source);
  parser_init(&parser, &lexer);

  while (parser.current.type != TOKEN_EOF) {
    Signature signature;

    if (parser_parse_signature(&parser, &signature)) {
      printer_print_signature(&signature);
    } else {
      /* omit */
      parser.current = lexer_next_token(parser.lexer);
    }
  }

  free(source);

  return EXIT_SUCCESS;
}
