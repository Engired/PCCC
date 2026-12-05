#ifndef PREPROCESS_H
#define PREPROCESS_H

/*
 *  Preprocessor intro, returns an owned const string (string_t)
 */

#ifdef __LOCAL_VISIBILITY

#include <stddef.h>

// pointer must mutate, that's fine
// NOTE: this is owned! you have to free it!
typedef char* string_t;

string_t preprocess(size_t slen, const char *const s);

#endif

#endif
