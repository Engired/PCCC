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

struct cli_t {
	enum cstd_t cstd;
	enum optlevel_t opt;
	bool allow_extensions;
};

struct cli_t cli_parse(const int argc, const char *const argv[static argc + 1]);

#endif
