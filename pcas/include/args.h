#ifndef ARGS_H
#define ARGS_H

/*
 *  Argument parser, `parse_args` is deliberately private and stripped from
 *  the final library.
 */

typedef struct Options {
	const char *input; // multiple files are not supported
	const char *output;
	const char *log;
	bool keep_all;
	bool only_preprocess;
} options_t;

#ifdef __LOCAL_VISIBILITY

typedef enum ArgError {
	A_OK,
	A_NONFATAL,
	A_FATAL,
} aerr_t;

aerr_t
parse_args(const int argv, const char *const argc[const static argv + 1]);

static options_t options = {
	.input = nullptr,
	.output = nullptr,
	.log = nullptr,
	.keep_all = false,
	.only_preprocess = false,
};

void debug_print_options();

#endif

#endif
