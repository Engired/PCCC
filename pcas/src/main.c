#define __LOCAL_VISIBILITY
#include "args.h"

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

	// setup environment from options

	return 0;
}
