
#include <stdio.h>
#include <stdlib.h>

#include "lexer.h"
#include "parser.h"
#include "printer.h"

#define SOURCE_BUFFER_SIZE (1024 * 1024)

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  FILE *file = fopen(argv[1], "r");

  if (file == NULL) {
    perror("Failed to open input file");
    return EXIT_FAILURE;
  }

  char source[SOURCE_BUFFER_SIZE];

  size_t bytes_read = fread(source, 1, sizeof(source) - 1, file);

  if (ferror(file)) {
    perror("Failed to read input file");
    fclose(file);
    return EXIT_FAILURE;
  }

  if (!feof(file)) {
    fprintf(stderr, "Input file is too large\n");
    fclose(file);
    return EXIT_FAILURE;
  }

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
      parser.current = lexer_next_token(parser.lexer);
    }
  }

  return EXIT_SUCCESS;
}
