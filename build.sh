#!/usr/bin/env sh
set -eu

if [ -z "${CC:-}" ]; then
	for __CC__ in "cc" "$(uname -m)-linux-"{gnu,musl}"-cc" "clang" "gcc"; do
		if command -v "$__CC__" >/dev/null 2>&1; then
			CC="$__CC__"
			break
		fi
	done
	unset __CC__
	if [ -z "${CC:-}" ]; then
		echo "Couldn't find C compiler; terminating..."
		exit 1
	fi
fi

rm -rf build && mkdir build

# Reflect any changes you make here in `compile_flags.txt` or clangd won't see them.
"$CC" -Wall -Wextra -Wpedantic -std=c23 ${CFLAGS:-} src/compiler.c -o build/compiler
