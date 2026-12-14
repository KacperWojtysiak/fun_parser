#include "printer.h"

#include <stdio.h>

void printer_print_signature(const Signature *signature) {
  printf("%s;\n", signature->value);
}