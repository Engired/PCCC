#include "cli.h"

#include <stdlib.h>

int main(const int argc, const char *const argv[static argc + 1]) {
	parse_cli(argc - 1, argv + 1);
	return EXIT_SUCCESS;
}
