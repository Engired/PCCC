#include "as.h"

#define __LOCAL_VISIBILITY
#include "env.h"
#include "preprocess.h"

#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <sys/mman.h>
#include <sys/stat.h> // apple likes being weird with this stuff by the way

error_t begin_assembler(options_t *opt) {
	setup_environment(opt);

	// load file
	// NOTE: if you can compile c23, you are probably posix. future issue
	int fd = open(opt->input, O_RDONLY);
	if (fd < 0) {
		const char *msg = strerror(errno);
		fputs(msg, output);
		fflush(output);
		return EC_FILEERROR;
	}

	struct stat filestat;

	if (fstat(fd, &filestat) != 0) {
		fputs("fatal error: fstat failed", output);
		fflush(output);
		return EC_FILEERROR;
	}

	// this isn't constant, it gets destroyed later
	// pointer can stay constant though
	char *const data = mmap(nullptr, filestat.st_size, PROT_READ, MAP_SHARED, fd, 0);
	if (data == MAP_FAILED) {
		fputs("fatal error: failed to mmap file", output);
		fflush(output);
		return EC_FILEERROR;
	}

	// preprocess (consumes data)
	// TODO: add error checking here
	string_t new_data = preprocess(filestat.st_size, data);

	// clean up file
	// these technically aren't related to each other so it's fine
	if (munmap(data, filestat.st_size) < 0 || close(fd) < 0) {
		const char *msg = strerror(errno);
		fputs(msg, output);
		fflush(output);
		return EC_FILEERROR;
	}

	if (false == opt->only_preprocess) {
		// TODO: assemble (consumes new_data)
	} else {
		// this goes into stdout usually right? will do that for now
		// TODO: add check for output if it was set before or after env setup
		fputs(new_data, stdout);
	}

	free(new_data);

	// TODO: turn into correct object format

	return EC_OK;
}

static const char *err_table[] = {
	"How did you get here? Check for EC_OK next time.\n",
	"error: unknown assembler error\n",
	"fatal error: failed to open input file, see above\n",
};

static_assert(
		(sizeof(err_table) / sizeof(void *)) ==
				__SECRET_INTERNALS_DO_NOT_USE_OR_YOU_WILL_BE_FIRED_EC_MAX,
		"invalid err_table length"
);

void print_asm_error(error_t err) {
	const char *msg = err_table[err];
	fputs(msg, output);
	fflush(output);
}
