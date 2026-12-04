#include "as.h"

#define __LOCAL_VISIBILITY
#include "env.h"

error_t begin_assembler(options_t *opt) {
	setup_environment(opt);

	// TODO: preprocess

	// TODO: assemble

	return EC_OK;
}

static const char *err_table[] = {
	"How did you get here? Check for EC_OK next time.",
	"error: unknown assembler error",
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
