#include "cli.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef enum ErrType {
	MISSING_FILE,
	MISSING_OPERAND,
	INVALID_OPERAND,
} cli_errtype_t;

typedef struct ErrInfo {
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
			return "missing operand for option '-%s'";
		case INVALID_OPERAND:
			return "invalid operand '%2$s' for option '-%1$s'";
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

#define rpt_inval_oprnd() cli_report_error( \
	(cli_errinfo_t) { \
		.arg = arg, \
		.value = value, \
		.errcode = INVALID_OPERAND, \
	}, \
	false \
)

static
void parse_cstd(
		struct cli_t *dst,
		const char *const arg,
		const char *const value
) {
	enum cstd_t result;
	char first, second;
	if ((first = *value) == '\0' || (second = *(value + 1)) == '\0' ||
			*(value + 2) != '\0') {
		rpt_inval_oprnd();
		return;
	};
	switch (first) {
		case '8':
			switch (second) {
				case '9':
					result = C89;
					break;
				default:
					rpt_inval_oprnd();
					return;
			}
			break;
		case '9':
			switch (second) {
				case '0':
					result = C90;
					break;
				case '9':
					result = C99;
					break;
				default:
					rpt_inval_oprnd();
					return;
			}
			break;
		case '1':
			switch (second) {
				case '1':
					result = C11;
					break;
				case '7':
					result = C17;
					break;
				default:
					rpt_inval_oprnd();
					return;
			}
			break;
		case '2':
			switch (second) {
				case '3':
					result = C23;
					break;
				case 'y':
					result = C2Y;
					break;
				default:
					rpt_inval_oprnd();
					return;
			}
			break;
		default:
			rpt_inval_oprnd();
			return;
	}
	dst->cstd = result;
}

struct cli_t
cli_parse(const int argc, const char *const argv[static argc + 1]) {
	struct cli_t dst = {
		.cstd = C23,
		.allow_extensions = false,
		.opt = OPT_NONE,
	};
	if (argc == 0) {
		cli_report_error(
				(cli_errinfo_t) {
						.arg = NULL,
						.value = NULL,
						.errcode = MISSING_FILE,
				},
				true
		);
		_exit(1);
	}
	bool seen_double_dash = false;
	const char *arg;
	while ((arg = *(argv++)) != NULL) {
		if (seen_double_dash || *arg != '-') {
			// Handle as operand
			continue;
		}
		// Skip past the initial '-'
		arg += 1;

		// If the entire arg is just "-", use stdin as a input file
		if (*arg == '\0') {
			continue;
		}

		if (strncmp(arg, "std=", 4) == 0) {
			const char *const value = arg + 4;
			if (*value == 'c') {
				dst.allow_extensions = false;
				parse_cstd(&dst, arg, value + 1);
				continue;
			}
			if (strncmp(value, "gnu", 3) == 0) {
				dst.allow_extensions = true;
				parse_cstd(&dst, arg, value + 3);
				continue;
			}
			cli_report_error(
					(cli_errinfo_t) {
							.arg = arg,
							.value = value,
							.errcode = strlen(value) ? MISSING_OPERAND : INVALID_OPERAND,
					},
					false
			);
			continue;
		}

		if (*arg == 'O') {
			const char *const value = arg + 1;
			// Check that there are no trailing characters
			if (*value != '\0' && *(value + 1) != '\0') {
				rpt_inval_oprnd();
				continue;
			}
			switch (*value) {
				case '\0':
					[[fallthrough]];
				case '0':
					dst.opt = OPT_NONE;
					break;
				case '1':
					dst.opt = OPT_MINIMAL;
					break;
				case '2':
					dst.opt = OPT_MODERATE;
					break;
				case '3':
					dst.opt = OPT_MAXIMUM;
					break;
				case 's':
					dst.opt = OPT_SIZE;
					break;
				default:
					rpt_inval_oprnd();
					continue;
			}
			continue;
		}
	}
	return dst;
}
