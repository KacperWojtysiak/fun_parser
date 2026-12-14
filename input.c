#include <stddef.h>
#include <stdint.h>

static int calculate(int a, int b);

extern int get_counter(void);

inline int compare_values(unsigned int first, unsigned int second);

static const char *get_name(void);

extern const char *get_version(void);

static char *find_buffer(void);

void initialize(void);

static void reset_counter(void) {}

int main(void) { return 0; }

/* Variables - should not be printed */
static int counter;
static uint32_t buffer[16];