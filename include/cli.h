#ifndef CLI_H
#define CLI_H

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
	NONE,
	// -O1
	MINIMAL,
	// -O2
	MODERATE,
	// -O3
	MAXIMUM,
	// -Os
	SIZE,
};

struct cli_t {
	enum cstd_t cstd;
	enum optlevel_t opt;
	bool pedantic_gnu;
};

struct cli_t cli_parse(const int argc, const char *argv[static argc + 1]);

#endif
