#define __LOCAL_VISIBILITY
#include "args.h"

const char *help_text =
		"PCAS (Programming Club Assembler)\n"
		"usage: pcas [options..] [--] filename\n"
		"  options:\n"
		"  -h | --help     print this text and exit\n"
		"  -o              set output location\n"
		"  --keep-all      buffer is always flushed, even on error\n"
		"  -v | --version  print version information\n"
		"  -l | --log-file send messages to a log file rather than stderr\n"
		"  -f | --format   set output format (see --f? for valid options) [NOT YET "
		"IMPLEMENTED]\n"
		"  -E              preprocess only\n"
		"  -a | --arch     set architecture (see --a? for valid options) [NOT YET "
		"IMPLEMENTED]\n"
		"";

#ifndef VERSION
#define VERSION "v0.1.0"
#endif

const char *vers_text = "PCAS version " VERSION;

#define ENFORCE_SINGULAR(opt, c) { \
		if (c != '\0') { \
			fprintf(stderr, "long args require `--` (did you mean %.*s?)\n", 2, opt); \
			return A_FATAL; \
		} \
	}

options_t options = {
	.input = nullptr,
	.output = nullptr,
	.log = nullptr,
	.keep_all = false,
	.only_preprocess = false,
};

#include <stdio.h>
#include <string.h>

aerr_t arg_string(
		const char **const s,
		int *opt_offset,
		const int argv,
		const char *const argc[const static argv + 1]
) {
	switch (argc[*opt_offset][2]) {
		case '\0': {
			if (*opt_offset + 1 >= argv) {
				fprintf(stderr, "expected argument after '%s'\n", argc[*opt_offset]);
				return A_FATAL;
			}
			*s = argc[++(*opt_offset)];
			if (*s[0] == '-') {
				fprintf(stderr, "operand must not be an option: %s\n", *s);
				return A_FATAL;
			}
		} break;
		case '=':
			*s = &argc[*opt_offset][3];
			if (*s[0] == '\0') {
				fprintf(stderr, "no input after '=': %s\n", argc[*opt_offset]);
				return A_FATAL;
			}
			break;
		default:
			fprintf(
					stderr,
					"long args should be prefixed with --: %s\n",
					argc[*opt_offset]
			);
			return A_FATAL;
			break;
	}

	return A_OK;
}

aerr_t
parse_args(const int argv, const char *const argc[const static argv + 1]) {
	for (int opt_offset = 1; opt_offset < argv; opt_offset++) {
		// always valid, will be null if not
		if (argc[opt_offset][0] == '-') {
			if (argc[opt_offset][1] == '-') {
				// long args
				if (strcmp("version", &argc[opt_offset][2]) == 0) {
					puts(vers_text);
					return A_NONFATAL;
				} else if (strcmp("help", &argc[opt_offset][2]) == 0) {
					puts(help_text);
					return A_NONFATAL;
				} else if (strcmp("keep-all", &argc[opt_offset][2]) == 0) {
					options.keep_all = true;
				}

				continue;
			}

			// short args
			// NOTE: we're not doing posix style combinations
			switch (argc[opt_offset][1]) {
				case 'v':
					ENFORCE_SINGULAR(argc[opt_offset], argc[opt_offset][2]);
					puts(vers_text);
					return A_NONFATAL;
				case 'h':
					ENFORCE_SINGULAR(argc[opt_offset], argc[opt_offset][2]);
					puts(help_text);
					return A_NONFATAL;
				case 'E':
					ENFORCE_SINGULAR(argc[opt_offset], argc[opt_offset][2]);
					options.only_preprocess = true;
					break;
				case 'l': {
					aerr_t err_chk = arg_string(&options.log, &opt_offset, argv, argc);
					if (err_chk != A_OK) {
						return err_chk;
					}
				} break;
				case 'o': {
					aerr_t err_chk = arg_string(&options.output, &opt_offset, argv, argc);
					if (err_chk != A_OK) {
						return err_chk;
					}
				} break;
				default:
					fprintf(stderr, "unknown argument: %s\n", argc[opt_offset]);
					return A_FATAL;
			}

			continue;
		}

		// must be a named argument from this point on
		if (options.input != nullptr) {
			fprintf(
					stderr,
					"multiple input files are not supported: %s (previously got %s)\n",
					argc[opt_offset],
					options.input
			);
			return A_FATAL;
		}

		options.input = argc[opt_offset];
	}

	return A_OK;
}

#define CHK_PRINT(s) s ? s : "null"
#define MSG_BOOL(b) b ? "true" : "false"

void debug_print_options() {
	// seriously, still no bool specifier? get it together
	printf(
			"input: %s\noutput: %s\nlog: %s\nkeep all: %s\nonly preprocess: %s\n",
			CHK_PRINT(options.input),
			CHK_PRINT(options.output),
			CHK_PRINT(options.log),
			MSG_BOOL(options.keep_all),
			MSG_BOOL(options.only_preprocess)
	);
}
