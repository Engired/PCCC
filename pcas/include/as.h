#ifndef AS_H
#define AS_H

/*
 *  Assembler intro (other programs will typically link to the symbols in here.)
 */

#include "args.h"

typedef enum ErrorCode {
	EC_OK = 0,
	EC_UNKNOWN,
} error_t;

error_t begin_assembler(const options_t *opt);
const char *asm_error_to_str(error_t err);

#endif
