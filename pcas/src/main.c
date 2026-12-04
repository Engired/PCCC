#include <stdio.h>

#define __LOCAL_VISIBILITY
#include "args.h"
#include "as.h"

int main(const int argv, const char *const argc[const static argv + 1]) {
	aerr_t errcode = parse_args(argv, argc);
	switch (errcode) {
		case A_NONFATAL:
			return 0;
		case A_FATAL:
			return -1;
		case A_OK:
			break;
	}

	debug_print_options();

	// hook into global parser symbol, environment is set up there
	error_t ascode = begin_assembler(&options);
	if (ascode != EC_OK) {
		print_asm_error(ascode);
	}

	return 0;
}
