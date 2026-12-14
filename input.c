#include <stddef.h>
#include <stdint.h>

static int calculate(int a, int b);

void initialize(void);

extern volatile uint32_t get_status(void);

static const char *get_name(void);

void process_data(const uint8_t *buffer, size_t length);

inline int compare_values(unsigned int first, unsigned int second);

static void reset_counter(void) {}

int main(void) { return 0; }

/* Not a function declaration */
static int counter;
static uint32_t buffer[16];
