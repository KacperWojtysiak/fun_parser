
#include <stddef.h>
#include <stdint.h>

static int calculate(int a, int b) { return a + b; }

extern int get_counter(void) { return 42; }

inline int compare_values(unsigned int first, unsigned int second) {
  return first == second;
}

static const char *get_name(void) { return "example"; }

extern const char *get_version(void) { return "1.0"; }

static char *find_buffer(void) {
  static char buffer[16];
  return buffer;
}

void initialize(void) { /* Initialization */ }

static void reset_counter(void) { /* Reset counter */ }

int main(void) { return 0; }

/* Variables - should not be printed */
static int counter;
static uint32_t buffer[16];
