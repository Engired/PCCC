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

"$CC" -Wall -Wextra -Wpedantic -Wmissing-field-initializers \
	-std=c23 -g -Iinclude ${CFLAGS:-} \
	src/compiler.c src/cli.c src/tuple.c \
	-o build/pccc

ln -s pccc build/cc
ln -s pccc build/"$(uname -m)-linux-unknown-cc"
ln -s pccc build/"$(uname -m)-none-elf-cc"
ln -s pccc build/"$(uname -m)-elf-cc"
