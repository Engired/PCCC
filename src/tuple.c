#include "tuple.h"

#include <ctype.h>
#include <stddef.h>
#include <string.h>

static
bool parse_arch(
		architecture_t *const dst,
		size_t *const off_dst,
		const char *str
) {
	switch (*(str++)) {
		case 'a':
			if (strncmp(str, "md64", 4) == 0) {
				*off_dst = 5;
				*dst = ARCH_X86_64;
				return true;
			}
			if (strncmp(str, "rm", 2) == 0) {
				str += 2;
				if (strncmp(str, "64", 2) == 0) {
					*off_dst = 5;
					*dst = ARCH_AARCH64;
					return true;
				}
				*off_dst = strncmp(str, "32", 2) == 0 ? 5 : 3;
				*dst = ARCH_ARM32_LEGACY;
				return true;
			}
			if (strncmp(str, "arch", 4) == 0) {
				str += 4;
				if (strncmp(str, "64", 2) == 0) {
					*off_dst = 7;
					*dst = ARCH_AARCH64;
					return true;
				}
				if (strncmp(str, "32", 2) == 0) {
					*off_dst = 7;
					*dst = ARCH_AARCH32;
					return true;
				}
				return false;
			}
			return false;
		case 'i':
			if (isdigit(*(str++)) && *str != '0') {
				if (*(str++) != '8' || *(str++) != '6') {
					return false;
				}
				*off_dst = 4;
				*dst = ARCH_I386;
				return true;
			}
			return false;
		case 'x':
			if (strncmp(str, "86", 2) == 0) {
				str += 2;
				if (strncmp(str, "_64", 3) == 0) {
					str += 3;
					// Intel macs use 'x86_64h'
					*off_dst = *(str++) == 'h' ? 7 : 6;
					*dst = ARCH_X86_64;
					return true;
				}
				*off_dst = 3;
				*dst = ARCH_I386;
				return true;
			}
			if (strncmp(str, "64", 2) == 0) {
				*off_dst = 3;
				*dst = ARCH_X86_64;
				return true;
			}
			return false;
		default:
			return false;
	}
}

static
bool parse_vendor(
		vendor_t *const dst,
		size_t *const off_dst,
		const bool is_gcc_tuple,
		const char *str
) {
	switch (*(str++)) {
		case 'a':
			if (strncmp(str, "lpine", 5) == 0) {
				*off_dst = 6;
				*dst = VENDOR_ALPINE;
				return true;
			}
			if (strncmp(str, "md", 2) == 0) {
				*off_dst = 3;
				*dst = VENDOR_AMD;
				return true;
			}
			if (strncmp(str, "pple", 4) == 0) {
				*off_dst = 5;
				*dst = VENDOR_APPLE;
				return true;
			}
			break;
		case 'c':
			if (strncmp(str, "himera", 6) == 0) {
				*off_dst = 7;
				*dst = VENDOR_CHIMERA;
				return true;
			}
			break;
		case 'i':
			if (strncmp(str, "ntel", 4) == 0) {
				*off_dst = 5;
				*dst = VENDOR_INTEL;
				return true;
			}
			break;
		case 'm':
			if (strncmp(str, "avitix", 6) == 0) {
				*off_dst = 7;
				*dst = VENDOR_MAVITIX;
				return true;
			}
			if (strncmp(str, "esa", 3) == 0) {
				*off_dst = 4;
				*dst = VENDOR_MESA;
				return true;
			}
			if (strncmp(str, "eta", 3) == 0) {
				*off_dst = 4;
				*dst = VENDOR_META;
				return true;
			}
			if (strncmp(str, "ti", 2) == 0) {
				*off_dst = 3;
				*dst = VENDOR_MIPS_TECH;
				return true;
			}
			break;
		case 'n':
			if (strncmp(str, "intendo", 7) == 0) {
				*off_dst = 8;
				*dst = VENDOR_NINTENDO;
				return true;
			}
			if (strncmp(str, "vidia", 5) == 0) {
				*off_dst = 6;
				*dst = VENDOR_NVIDIA;
				return true;
			}
			break;
		case 'p':
			if (*str == 'c') {
				*off_dst = 2;
				*dst = VENDOR_PC;
				return true;
			}
			break;
		case 's':
			if (strncmp(str, "ony", 3) == 0) {
				*off_dst = 4;
				*dst = VENDOR_SONY;
				return true;
			}
			if (strncmp(str, "use", 3) == 0) {
				*off_dst = 4;
				*dst = VENDOR_SUSE;
				return true;
			}
			break;
		case 'u':
			if (strncmp(str, "nknown", 6) == 0) {
				// GCC tuples omit 'unknown' for vendor.
				if (is_gcc_tuple) {
					return false;
				}
				*off_dst = 7;
				*dst = VENDOR_UNKNOWN;
				return true;
			}
			if (strncmp(str, "wp", 2) == 0) {
				*off_dst = 3;
				*dst = VENDOR_UWP;
				return true;
			}
			break;
		default:
			break;
	}
	if (is_gcc_tuple) {
		return false;
	}
	*off_dst = strchr(str, '-') + 1 - str;
	*dst = VENDOR_UNKNOWN;
	return true;
}

static
bool parse_os(
		operating_system_t *const dst,
		size_t *const off_dst,
		const bool is_gcc_tuple,
		const char *str
) {
	switch (*(str++)) {
		case 'd':
			if (strncmp(str, "arwin", 5) == 0) {
				*off_dst = 6;
				*dst = OS_DARWIN;
				return true;
			}
			if (strncmp(str, "dragonfly", 9) == 0) {
				*off_dst = 10;
				*dst = OS_DRAGONFLYBSD;
				return true;
			}
			if (strncmp(str, "riverkit", 8) == 0) {
				*off_dst = 9;
				*dst = OS_DRIVERKIT;
				return true;
			}
			return false;
		case 'e':
			if (strncmp(str, "lfiamcu", 7) == 0) {
				*off_dst = 8;
				*dst = OS_ELFIAMCU;
				return true;
			}
			if (strncmp(str, "mscripten", 9) == 0) {
				*off_dst = 10;
				*dst = OS_EMSCRIPTEN;
				return true;
			}
			return false;
		case 'l':
			if (strncmp(str, "inux", 4) == 0) {
				*off_dst = 5;
				*dst = OS_LINUX;
				return true;
			}
			return false;
		case 'm':
			if (strncmp(str, "acosx", 5) == 0) {
				*off_dst = 6;
				*dst = OS_MACOSX;
				return true;
			}
			if (strncmp(str, "esa3d", 5) == 0) {
				*off_dst = 6;
				*dst = OS_MESA3D;
				return true;
			}
			return false;
		case 'n':
			if (strncmp(str, "etbsd", 5) == 0) {
				*off_dst = 6;
				*dst = OS_NETBSD;
				return true;
			}
			if (strncmp(str, "one", 3) == 0) {
				*off_dst = 4;
				*dst = OS_NONE;
				return true;
			}
			return false;
		case 'p':
			if (*str == 's') {
				switch (*(str++)) {
					case '4':
						*off_dst = 3;
						*dst = OS_PS4;
						return true;
					case '5':
						*off_dst = 3;
						*dst = OS_PS5;
						return true;
					default:
						return false;
				}
			}
			return false;
		case 's':
			if (strncmp(str, "olaris", 6) == 0) {
				*off_dst = 7;
				*dst = OS_SOLARIS;
				return true;
			}
			if (strncmp(str, "witch", 5) == 0) {
				*off_dst = 6;
				*dst = OS_SWITCH;
				return true;
			}
			return false;
		case 'u':
			if (strncmp(str, "efi", 3) == 0) {
				*off_dst = 4;
				*dst = OS_UEFI;
				return true;
			}
			if (strncmp(str, "nknown", 6) == 0) {
				if (is_gcc_tuple) {
					return false;
				}
				*off_dst = 7;
				*dst = OS_UNKNOWN;
				return true;
			}
			return false;
		case 'v':
			if (strncmp(str, "ulkan", 5) == 0) {
				*off_dst = 6;
				*dst = OS_VULKAN;
				return true;
			}
			return false;
		case 'w':
			if (strncmp(str, "asi", 3) == 0) {
				str += 3;
				if (*(str++) == 'p') {
					switch (*(str++)) {
						case '1':
							*off_dst = 6;
							*dst = OS_WASI_P1;
							return true;
						case '2':
							*off_dst = 6;
							*dst = OS_WASI_P2;
							return true;
						case '3':
							*off_dst = 6;
							*dst = OS_WASI_P3;
							return true;
						default:
							return false;
					}
				}
				*off_dst = 4;
				*dst = OS_WASI;
				return true;
			}
			if (strncmp(str, "64", 2) == 0) {
				*off_dst = 3;
				*dst = OS_WINDOWS;
				return true;
			}
			if (strncmp(str, "in", 2) == 0) {
				str += 2;
				if (strncmp(str, "dows", 4) == 0) {
					*off_dst = 7;
					*dst = OS_WINDOWS;
					return true;
				}
				if (strncmp(str, "32", 2) == 0 || strncmp(str, "64", 2) == 0) {
					*off_dst = 5;
					*dst = OS_WINDOWS;
					return true;
				}
				return false;
			}
			return false;
		default:
			return false;
	}
}

static
bool parse_env(
		environment_t *const dst,
		size_t *const off_dst,
		const char *str
) {
	switch (*(str++)) {
		case 'a':
			if (strncmp(str, "ndroid", 6) == 0) {
				*off_dst = 7;
				*dst = ENV_ANDROID;
				return true;
			}
			return false;
		case 'c':
			if (strncmp(str, "osmo", 4) == 0) {
				str += 4;
				*off_dst = strncmp(str, "politan", 7) == 0 ? 12 : 5;
				*dst = ENV_COSMOPOLITAN;
				return true;
			}
			return false;
		case 'e':
			if (strncmp(str, "abi", 3) == 0) {
				str += 3;
				if (strncmp(str, "hf", 2)) {
					*off_dst = 6;
					*dst = ENV_EABI_HF;
					return true;
				}
				*off_dst = 4;
				*dst = ENV_EABI;
				return true;
			}
			if (strncmp(str, "lf", 2) == 0) {
				*off_dst = 3;
				*dst = ENV_ELF;
				return true;
			}
			return false;
		case 'g':
			if (strncmp(str, "nu", 2) == 0) {
				str += 2;
				if (strncmp(str, "abi64", 5) == 0) {
					*off_dst = 8;
					*dst = ENV_GNU_ABI_64;
					return true;
				}
				if (strncmp(str, "abin32", 6) == 0) {
					*off_dst = 9;
					*dst = ENV_GNU_ABI_N32;
					return true;
				}
				if (strncmp(str, "eabi", 4) == 0) {
					str += 4;
					if (strncmp(str, "hf", 2) == 0) {
						str += 2;
						if (strncmp(str, "t64", 3) == 0) {
							*off_dst = 12;
							*dst = ENV_GNU_EABI_HF_TIME_T_64;
							return true;
						}
						*off_dst = 9;
						*dst = ENV_GNU_EABI_HF;
						return true;
					}
					if (strncmp(str, "t64", 3) == 0) {
						*off_dst = 10;
						*dst = ENV_GNU_EABI_TIME_T_64;
						return true;
					}
					*off_dst = 7;
					*dst = ENV_GNU_EABI;
					return true;
				}
				if (strncmp(str, "f32", 3) == 0) {
					*off_dst = 6;
					*dst = ENV_GNU_F32;
					return true;
				}
				if (strncmp(str, "f64", 3) == 0) {
					*off_dst = 6;
					*dst = ENV_GNU_F64;
					return true;
				}
				if (strncmp(str, "x32", 3) == 0 || strncmp(str, "_ilp32", 6) == 0) {
					*off_dst = *str == 'x' ? 6 : 9;
					*dst = ENV_GNU_ILP32;
					return true;
				}
				if (strncmp(str, "sf", 2) == 0) {
					*off_dst = 5;
					*dst = ENV_GNU_SF;
					return true;
				}
				if (strncmp(str, "t64", 3) == 0) {
					*off_dst = 6;
					*dst = ENV_GNU_TIME_T_64;
					return true;
				}
				*off_dst = 3;
				*dst = ENV_GNU;
				return true;
			}
			return false;
		case 'm':
			if (strncmp(str, "acabi", 5) == 0) {
				*off_dst = 6;
				*dst = ENV_MAC_ABI;
				return true;
			}
			if (strncmp(str, "avitix", 6) == 0) {
				*off_dst = 7;
				*dst = ENV_MAVITIX;
				return true;
			}
			if (strncmp(str, "ingw", 4) == 0) {
				str += 4;
				*off_dst =
						strncmp(str, "64", 2) == 0 || strncmp(str, "32", 2) == 0 ? 7 : 5;
				*dst = ENV_MINGW;
				return false;
			}
			if (strncmp(str, "libc", 4) == 0) {
				*off_dst = 5;
				*dst = ENV_MLIBC;
				return true;
			}
			if (strncmp(str, "svc", 3) == 0) {
				*off_dst = 4;
				*dst = ENV_MSVC;
				return true;
			}
			if (strncmp(str, "usl", 3) == 0) {
				str += 3;
				if (strncmp(str, "abi64", 5) == 0) {
					*off_dst = 9;
					*dst = ENV_MUSL_ABI_64;
					return true;
				}
				if (strncmp(str, "abin32", 6) == 0) {
					*off_dst = 10;
					*dst = ENV_MUSL_ABI_N32;
					return true;
				}
				if (strncmp(str, "eabi", 4) == 0) {
					str += 4;
					if (strncmp(str, "hf", 2)) {
						*off_dst = 10;
						*dst = ENV_MUSL_EABI_HF;
						return true;
					}
					*off_dst = 8;
					*dst = ENV_MUSL_EABI;
					return true;
				}
				if (strncmp(str, "f32", 3) == 0) {
					*off_dst = 7;
					*dst = ENV_MUSL_F32;
					return true;
				}
				if (strncmp(str, "x32", 3) == 0 || strncmp(str, "_ilp32", 6) == 0) {
					*off_dst = *str == 'x' ? 7 : 10;
					*dst = ENV_MUSL_ILP32;
					return true;
				}
				if (strncmp(str, "sf", 2) == 0) {
					*off_dst = 6;
					*dst = ENV_MUSL_SF;
					return true;
				}
				if (strncmp(str, "wali", 4) == 0) {
					*off_dst = 8;
					*dst = ENV_MUSL_WALI;
					return true;
				}
				*off_dst = 4;
				*dst = ENV_MUSL;
				return true;
			}
			return false;
		case 'n':
			if (strncmp(str, "ewlib", 5) == 0) {
				*off_dst = 6;
				*dst = ENV_NEWLIB;
				return true;
			}
			if (strncmp(str, "one", 3) == 0) {
				*off_dst = 4;
				*dst = ENV_NONE;
				return true;
			}
			return false;
		case 'u':
			if (strncmp(str, "clibc", 5) == 0) {
				*off_dst = 6;
				*dst = ENV_UCLIBC;
				return true;
			}
			if (strncmp(str, "nknown", 6) == 0) {
				*off_dst = 7;
				*dst = ENV_UNKNOWN;
				return true;
			}
			return false;
		default:
			return false;
	}
}

#define check_valid() { \
	str += offset; \
	offset = 0; \
	if (*(str++) != '-') { \
		return false; \
	} \
}

bool tuple_parse(tuple_t *const dst, const char *str) {
	size_t offset = 0;
	if (!parse_arch(&dst->arch, &offset, str)) {
		return false;
	}
	check_valid();
	if (!parse_vendor(&dst->vendor, &offset, false, str)) {
		return false;
	}
	check_valid();
	if (!parse_os(&dst->os, &offset, false, str)) {
		return false;
	}
	check_valid();
	if (!parse_env(&dst->env, &offset, str)) {
		return false;
	}
	return true;
}

bool tuple_parse_gcc_progname(
		tuple_t *const dst,
		const char **const dst_progname,
		const char *str
) {
	size_t offset = 0;
	if (!parse_arch(&dst->arch, &offset, str)) {
		return false;
	}
	check_valid();
	if (!parse_vendor(&dst->vendor, &offset, true, str)) {
		// GCC-style triples allow omitting the vendor if it is 'unknown'
		// This is still a failure case, and we shouldn't skip ahead past the next
		// '-', since we want to re-parse this portion of the triple as the os.
		dst->vendor = VENDOR_UNKNOWN;
		// Need to offset this so the `check_valid` macro passes.
		str -= 1;
	}
	check_valid();
	if (!parse_os(&dst->os, &offset, true, str)) {
		dst->os = OS_UNKNOWN;
		str -= 1;
	}
	check_valid();
	if (!parse_env(&dst->env, &offset, str)) {
		return false;
	}
	check_valid();
	if (dst_progname != nullptr) {
		*dst_progname = str;
	}
	return true;
}

// FIXME: Mostly a stub.
tuple_t tuple_native(void) {
	return (tuple_t) {
		.arch = tuple_arch_native(),
		.vendor = tuple_vendor_native(),
		.os = tuple_os_native(),
		.env = tuple_env_native(),
		.is_be = tuple_is_be_native(),
	};
}

inline
architecture_t tuple_arch_native(void) {
	return ARCH_X86_64;
}

inline
vendor_t tuple_vendor_native(void) {
	return VENDOR_PC;
}

inline
operating_system_t tuple_os_native(void) {
#if defined(__linux__) || defined(__linux)
	return OS_LINUX;
#elif defined(_WIN16) || defined(_WIN32) || defined(_WIN64) ||                 \
		defined(__WIN32__) || defined(__TOS_WIN__) || defined(__WINDOWS__)
	return OS_WIN;
#else
	return OS_UNKNOWN;
#endif
}

inline
environment_t tuple_env_native(void) {
#ifdef __GLIBC__
	return ENV_GNU;
#elifdef __MAVITIX_LIBC__
	return ENV_MAVITIX;
#else
	return ENV_MUSL;
#endif
}

inline
bool tuple_is_be_native(void) {
#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
	return false;
#else
	return true;
#endif
}
