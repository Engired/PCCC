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

"$CC" -Iinclude/ -Wall -Wextra -Wpedantic -Wmissing-field-initializers -std=c23 -g ${CFLAGS:-} \
			src/main.c src/args.c src/as.c src/env.c -o build/pcas
