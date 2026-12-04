#ifndef ENV_H
#define ENV_H

#include "args.h"
#include <stdio.h>

/*
 *  Fixes nullptrs and defines some global state mangagement in a given
 *  options struct.
 */

#ifdef __LOCAL_VISIBILITY

static FILE *output = nullptr;

void setup_environment(options_t *opt);

#endif

#endif
