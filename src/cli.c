#include "cli.h"

#include <stdio.h>	// NULL, fprintf, stderr
#include <string.h> // strncmp, strlen
#include <unistd.h> // _exit

typedef enum ErrType {
	MISSING_FILE,
	MISSING_OPERAND,
	INVALID_OPERAND,
} cli_errtype_t;

typedef struct ErrInfo {
	// FIXME: How do we null-terminate this to seperate the pre '=' part?
	const char *const arg;
	const char *const value;
	const cli_errtype_t errcode;
} cli_errinfo_t;

// NOTE: This is a nonstandard extension.
extern const char *__progname;

static
const char *cli_describe_err(const cli_errtype_t code) {
	switch (code) {
		case MISSING_FILE:
			return "missing file";
		case MISSING_OPERAND:
			return "missing operand for option '%s'";
		case INVALID_OPERAND:
			return "invalid operand '%2$s' for option '%1$s'";
		default:
			return "ice: undocumented cli error type";
	}
}

static
void cli_report_error(const cli_errinfo_t error, bool fatal) {
	// TODO: Colours
	fprintf(stderr, "%s: %s: ", __progname, fatal ? "fatal error" : "error");
	fprintf(stderr, cli_describe_err(error.errcode), error.arg, error.value);
	putc('\n', stderr);
}

static
void parse_cstd(
		struct cli_t *dst,
		const char *const arg,
		const char *const value
) {
	enum cstd_t result;
	// TODO: Could probably make this more efficient via manually comparing the
	// two bytes instead of doing `strncmp` this many times.
	if (strncmp(value, "89", 2) == 0) {
		result = C89;
	} else if (strncmp(value, "90", 2) == 0) {
		result = C90;
	} else if (strncmp(value, "99", 2) == 0) {
		result = C99;
	} else if (strncmp(value, "11", 2) == 0) {
		result = C11;
	} else if (strncmp(value, "17", 2) == 0) {
		result = C17;
	} else if (strncmp(value, "23", 2) == 0) {
		result = C23;
	} else if (strncmp(value, "2y", 2) == 0) {
		result = C2Y;
	} else {
		cli_report_error(
				(cli_errinfo_t) { .arg = arg,
						.value = value,
						.errcode = INVALID_OPERAND },
				false
		);
		return;
	}
	dst->cstd = result;
}

struct cli_t cli_parse(const int argc, const char *argv[static argc + 1]) {
	struct cli_t dst = {
		.cstd = C23,
		.pedantic_gnu = true,
		.opt = NONE,
	};
	if (argc == 0) {
		cli_report_error(
				(cli_errinfo_t) { .arg = NULL, .value = NULL, .errcode = MISSING_FILE },
				true
		);
		_exit(1);
	}
	bool seen_double_dash = false;
	while (argv != NULL) {
		const char *const arg = *argv++;
		if (arg == NULL) {
			break;
		}
		if (seen_double_dash) {
			// Handle as operand
			continue;
		}
		if (*arg != '-') {
			// Handle as operand
			continue;
		}
		if (strncmp(arg, "-std=", 5) == 0) {
			const char *const value = arg + 5;
			if (*value == 'c') {
				dst.pedantic_gnu = true;
				parse_cstd(&dst, arg, value + 1);
				continue;
			}
			if (strncmp(value, "gnu", 3) == 0) {
				dst.pedantic_gnu = false;
				parse_cstd(&dst, arg, value + 3);
				continue;
			}
			cli_report_error(
					(cli_errinfo_t) { .arg = arg,
							.value = value,
							.errcode = strlen(value) ? MISSING_OPERAND : INVALID_OPERAND },
					false
			);
			continue;
		}
		if (strncmp(arg, "-O", 2) == 0) {
			char value = *(arg + 2);
			switch (value) {
				case '\0':
					[[fallthrough]];
				case '0':
					dst.opt = NONE;
					break;
				case '1':
					dst.opt = MINIMAL;
					break;
				case '2':
					dst.opt = MODERATE;
					break;
				case '3':
					dst.opt = MAXIMUM;
					break;
				case 's':
					dst.opt = SIZE;
					break;
				default:
					cli_report_error(
							(cli_errinfo_t) {
									.arg = arg,
									.value = arg + 2,
									.errcode = INVALID_OPERAND,
							},
							false
					);
					// try next arg (non-fatal error)
					continue;
			}

			// NOTE: since we're being strict, we can and should do this
			if (value != '\0' && *(arg + 3) != '\0') {
				cli_report_error(
						(cli_errinfo_t) {
								.arg = arg,
								.value = arg + 2,
								.errcode = INVALID_OPERAND,
						},
						false
				);
			}

			// next arg
			continue;
		}
	}
	return dst;
}
