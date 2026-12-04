#define __LOCAL_VISIBILITY
#include "env.h"

#include <errno.h>
#include <stdlib.h>
#include <string.h>

void setup_environment(options_t *opt) {
	output = stderr;

	if (opt->output == nullptr) {
		// TODO: replace this with a format appropriate string
		opt->output = "a.out";
	}

	if (opt->log != nullptr) {
		// file is cleaned up by the process, I'm not worrying about it
		FILE *test = fopen(opt->log, "a");
		if (test == nullptr) {
			const char *msg = strerror(errno);
			fputs(msg, stderr);
			fflush(stderr); // out of principle, not really needed
			exit(-1);
		}

		output = test;
	}
}
