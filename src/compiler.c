#include "cli.h"

#include <stdlib.h>

int main(const int argc, const char *const argv[static const argc + 1]) {
	const struct cli_t cli = cli_parse(argc - 1, argv + 1);
	return EXIT_SUCCESS;
}
