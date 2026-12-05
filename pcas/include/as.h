#ifndef AS_H
#define AS_H

/*
 *  Assembler intro (other programs will typically link to the symbols in here.)
 */

#include "args.h"

// This is for post-compilation status, there is error checking as part of
// the assembler itself. Ideally there should never be an error coming from
// CC -> assembler, so there is no way to disable it as of now.
typedef enum ErrorCode {
	EC_OK = 0,
	EC_UNKNOWN,
	EC_FILEERROR,
	__SECRET_INTERNALS_DO_NOT_USE_OR_YOU_WILL_BE_FIRED_EC_MAX,
} error_t;

error_t begin_assembler(options_t *opt);
void print_asm_error(error_t err);

#endif
