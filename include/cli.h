#ifndef CLI_H
#define CLI_H

#include "tuple.h"

enum cstd_t {
	C89,
	C90,
	C99,
	C11,
	C17,
	C23,
	C2Y,
};

enum optlevel_t {
	// -O0
	OPT_NONE,
	// -O1
	OPT_MINIMAL,
	// -O2
	OPT_MODERATE,
	// -O3
	OPT_MAXIMUM,
	// -Os
	OPT_SIZE,
};

enum cli_operation_t {
	CLI_OP_PREPROCESS,
	CLI_OP_ASM,
	CLI_OP_OBJ,
	CLI_OP_FULL,
};

struct cli_t {
	tuple_t target;
	enum cstd_t cstd;
	enum optlevel_t opt;
	enum cli_operation_t operation;
	bool allow_extensions;
};

struct cli_t cli_parse(const int argc, const char *const argv[static argc + 1]);

#endif
