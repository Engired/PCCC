#include "cli.h"
#include "tuple.h"

#include <stdio.h>
#include <string.h>
#include <unistd.h>

typedef enum ErrType {
	MISSING_FILE,
	MISSING_OPERAND,
	INVALID_OPERAND,
	UNRECOGNISED_OPTION,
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
		case UNRECOGNISED_OPTION:
			return "unrecognised option '-%s'";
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
bool parse_cstd(enum cstd_t *dst, const char *const value) {
	char first, second;
	if ((first = *value) == '\0' || (second = *(value + 1)) == '\0' ||
			*(value + 2) != '\0') {
		return false;
	};
	switch (first) {
		case '8':
			switch (second) {
				case '9':
					*dst = C89;
					break;
				default:
					return false;
			}
			break;
		case '9':
			switch (second) {
				case '0':
					*dst = C90;
					break;
				case '9':
					*dst = C99;
					break;
				default:
					return false;
			}
			break;
		case '1':
			switch (second) {
				case '1':
					*dst = C11;
					break;
				case '7':
					*dst = C17;
					break;
				default:
					return false;
			}
			break;
		case '2':
			switch (second) {
				case '3':
					*dst = C23;
					break;
				case 'y':
					*dst = C2Y;
					break;
				default:
					return false;
			}
			break;
		default:
			return false;
	}
	return true;
}

static inline
const char *slice_progname(const char *const progname) {
	const char *const sep = strrchr(progname, '/');
	return *sep == '\0' ? progname : sep + 1;
}

static inline
struct cli_t cli_default(const char *const progname) {
	struct cli_t dst;

	dst.opt = OPT_NONE;
	dst.operation = CLI_OP_FULL;
	dst.allow_extensions = false;

	{
		const char *real_progname;
		if (!tuple_parse_gcc_progname(&dst.target, &real_progname, progname)) {
			dst.target = tuple_native();
			real_progname = progname;
		}
		if (*real_progname == 'c') {
			real_progname++;
			if (!parse_cstd(&dst.cstd, real_progname)) {
				if (strcmp(real_progname, "pp") == 0 ||
						strcmp(real_progname, "lang-cpp") == 0) {
					dst.operation = CLI_OP_PREPROCESS;
				}
			}
		} else if (strcmp(real_progname, "ld")) {
		}
	};
	return dst;
}

struct cli_t
cli_parse(const int argc, const char *const argv[static argc + 1]) {
	struct cli_t dst = cli_default(slice_progname(*(argv - 1)));
	if (argc == 0) {
		cli_report_error(
				(cli_errinfo_t) {
						.arg = nullptr,
						.value = nullptr,
						.errcode = MISSING_FILE,
				},
				true
		);
		_exit(1);
	}
	bool seen_double_dash = false;
	const char *arg;
	while ((arg = *(argv++)) != nullptr) {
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

		if (*arg == 'E' && *(arg + 1) == '\0') {
			dst.operation = CLI_OP_PREPROCESS;
			continue;
		}
		if (*arg == 'S' && *(arg + 1) == '\0') {
			dst.operation = CLI_OP_ASM;
			continue;
		}
		if (*arg == 'c' && *(arg + 1) == '\0') {
			dst.operation = CLI_OP_OBJ;
			continue;
		}

		// Replicate Clang's odd `target` option semantics.
		if (strcmp(arg, "target") == 0 || strncmp(arg, "-target=", 8) == 0) {
			const bool is_long = *arg == '-';
			const char *const value = is_long ? arg + 8 : *(argv++);
			if (value == nullptr) {
				cli_report_error(
						(cli_errinfo_t) {
								.arg = arg,
								.value = value,
								.errcode = MISSING_OPERAND,
						},
						false
				);
				// No point continuing if we're out of arguments.
				break;
			}
			// Don't use `dst.target` directly in case this fails
			tuple_t target;
			if (!tuple_parse(&target, value)) {
				rpt_inval_oprnd();
				continue;
			}
			dst.target = target;
			continue;
		}

		if (strncmp(arg, "std=", 4) == 0) {
			const char *value = arg + 4;
			if (*value == 'c') {
				value += 1;
				if (!parse_cstd(&dst.cstd, value)) {
					rpt_inval_oprnd();
					continue;
				}
				dst.allow_extensions = false;
				continue;
			}
			if (strncmp(value, "gnu", 3) == 0) {
				value += 3;
				if (!parse_cstd(&dst.cstd, value)) {
					rpt_inval_oprnd();
					continue;
				}
				dst.allow_extensions = true;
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

		cli_report_error(
				(cli_errinfo_t) {
						.arg = arg,
						.value = nullptr,
						.errcode = UNRECOGNISED_OPTION,
				},
				false
		);
	}
	return dst;
}
