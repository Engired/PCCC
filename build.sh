#!/usr/bin/env sh
set -eu

set CC=${cc:=}

"$CC" -Wall -Wextra -Wpedantic -std=c23 $CFLAGS compiler.c -o compiler
