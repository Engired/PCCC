#define __LOCAL_VISIBILITY
#include "preprocess.h"

#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define STRIP_TILL_NL(view, offset) do { \
			size_t j = offset + 1; \
			for (; j < slen; j++) { \
				if (view[j] == '\n') { \
					--j; \
					break; \
				} else if (view[j] == '\r' && view[j + 1] == '\n') { \
					--j; \
				} \
			} \
			memset(&view[offset], ' ', j - offset + 1); \
			offset = j + 1; \
		} while (0)

string_t preprocess(size_t slen, const char *const s) {
	// at minimum it'll probably be this, we safety check things anyway
	size_t r_size = slen;
	const string_t result = (string_t)calloc(r_size, 1);
	puts("beginning preprocess....\n");

	// move out of const explicitly to own a mutable view
	// this ensures the original result isn't lost for any reason
	string_t view = (string_t)result;

	// this is multistage, it cannot be made more efficient to match spec

	// copy over, and then remove all '\n' / '\r\n' after /
	memcpy((void*)result, (const void*)s, slen);
	for (size_t i = 0; i < slen; i++) {
		if (view[i] == '\\') {
			// are the next characters new line? then strip
			switch (view[i + 1]) {
				case '\r':
					if (view[i + 2] == '\n') {
						// now strip, thank you windows
						memset(&view[i], ' ', 3);
					}
					break;
				case '\n':
					memset(&view[i], ' ', 2);
					break;
				default:
					continue;
			}
		}
	}

	// DEBUGGING!!! REMOVE LATER!!!!!
	// GET ANNOYED AT ME IF THIS IS STILL IN HERE WHEN I COMMIT
	puts(result);

	// remove comments
	for (size_t i = 0; i < slen; i++) {
		if (view[i] == ';') {
			STRIP_TILL_NL(view, i);
		}
	}

	puts(result);

	// strip %line directives for now
	for (size_t i = 0; i < slen; i++) {
		if (view[i] == '%') {
			if (strncmp(&view[i + 1], "line", 4) == 0) {
				STRIP_TILL_NL(view, i);
			}
		}
	}

	puts(result);

	// SAME WITH THESE! NOBODY NEEDS TO KNOW
	puts("done...\n");

	return result;
}
