#include "cli.h"

#include <stdio.h>
#include <stdlib.h>

int main(const int argc, const char *const argv[const static argc + 1]) {
	const struct cli_t cli = cli_parse(argc - 1, argv + 1);
	printf(
			"arch = %d\nvendor = %d\nos = %d\nenv = %d\n",
			cli.target.arch,
			cli.target.vendor,
			cli.target.os,
			cli.target.env
	);
	return EXIT_SUCCESS;
}
