#ifndef TUPLE_H
#define TUPLE_H

// https://llvm.org/doxygen/classllvm_1_1Triple.html

typedef enum Architecture {
	// Legacy ARM (32-bit)
	ARCH_ARM32_LEGACY,
	ARCH_AARCH32,
	ARCH_AARCH64,
	// https://en.wikipedia.org/wiki/ARC_%28processor%29
	ARCH_ARC,
	// https://en.wikipedia.org/wiki/AVR_microcontrollers
	ARCH_AVR,
	// https://docs.kernel.org/bpf/standardization/instruction-set.html
	ARCH_BPF,
	// https://en.wikipedia.org/wiki/C-SKY
	ARCH_CSKY,
	// https://github.com/microsoft/DirectXShaderCompiler/blob/main/docs/DXIL.rst
	ARCH_DXIL,
	// https://en.wikipedia.org/wiki/Qualcomm_Hexagon
	ARCH_HEXAGON,
	ARCH_LOONGARCH32,
	ARCH_LOONGARCH64,
	// https://en.wikipedia.org/wiki/Motorola_68000
	ARCH_M68K,
	ARCH_MIPS32,
	ARCH_MIPS64,
	// https://en.wikipedia.org/wiki/TI_MSP430
	ARCH_MSP340,
	// https://github.com/MediaTek-Labs/nanomips-docs/
	ARCH_NANOMIPS,
	ARCH_POWERPC32,
	ARCH_POWERPC64,
	// https://en.wikipedia.org/wiki/Radeon_HD_2000_series
	ARCH_R600,
	ARCH_AMDGPU,
	ARCH_RISCV32,
	ARCH_RISCV64,
	// https://en.wikipedia.org/wiki/SPARC
	ARCH_SPARC,
	// https://en.wikipedia.org/wiki/SPARC
	ARCH_SPARCV9,
	// https://en.wikipedia.org/wiki/IBM_Z
	ARCH_SYSTEM_Z,
	ARCH_TCE32,
	ARCH_TCE64,
	ARCH_THUMB,
	ARCH_I386,
	ARCH_X86_64,
	ARCH_XCORE,
	ARCH_XTENSA,
	ARCH_NVPTX32,
	ARCH_NVPTX64,
	ARCH_AMDIL32,
	ARCH_AMDIL64,
	// https://en.wikipedia.org/wiki/Heterogeneous_System_Architecture
	ARCH_HSAIL32,
	// https://en.wikipedia.org/wiki/Heterogeneous_System_Architecture
	ARCH_HSAIL64,
	// https://registry.khronos.org/SPIR/
	ARCH_SPIR32,
	// https://registry.khronos.org/SPIR/
	ARCH_SPIR64,
	// https://registry.khronos.org/SPIR-V/
	ARCH_SPIRV,
	// https://registry.khronos.org/SPIR-V/
	ARCH_SPIRV32,
	// https://registry.khronos.org/SPIR-V/
	ARCH_SPIRV64,
	ARCH_KALIMBA,
	ARCH_SHAVE,
	// https://q3k.org/lanai.html
	ARCH_LANAI,
	ARCH_WASM32,
	ARCH_WASM64,
	// https://developer.android.com/guide/topics/renderscript/compute
	ARCH_RENDERSCRIPT32,
	// https://developer.android.com/guide/topics/renderscript/compute
	ARCH_RENDERSCRIPT64,
	ARCH_VE,
} architecture_t;

// Vanity
typedef enum Vendor {
	VENDOR_ALPINE, // https://www.alpinelinux.org/
	VENDOR_AMD,
	VENDOR_APPLE,
	VENDOR_CHIMERA, // https://chimera-linux.org/
	VENDOR_CSR,
	VENDOR_FREESCALE,
	VENDOR_IBM,
	VENDOR_IMAGINATION_TECH,
	VENDOR_INTEL,
	VENDOR_MAVITIX,
	VENDOR_MESA, // https://mesa3d.org/
	VENDOR_META,
	VENDOR_MIPS_TECH,
	VENDOR_NINTENDO,
	VENDOR_NVIDIA,
	VENDOR_OPEN_EMBEDDED,
	VENDOR_PC,
	VENDOR_SONY,
	VENDOR_SUSE,
	VENDOR_UNKNOWN,
	VENDOR_UWP, // https://en.wikipedia.org/wiki/Universal_Windows_Platform
} vendor_t;

typedef enum OperatingSystem {
	OS_3DS,					 // Nintendo 3DS
	OS_AIX,					 // IBM AIX
	OS_AMDHSA,			 // AMD Heterogeneous System Architecture
	OS_AMDPAL,			 // AMD Programmable Array Logic
	OS_BRIDGEOS,		 // Apple bridgeOS
	OS_CHERIOT_RTOS, // CHERIoT RTOS
	OS_CHIPSTAR,		 // chipStar HIP/CUDA -> SPIR-V
	OS_CUDA,				 // NVIDIA CUDA
	OS_DARWIN,			 // Apple Darwin
	OS_DRAGONFLYBSD, // DragonFlyBSD
	OS_DRIVERKIT,		 // Apple DriverKit (Device Drivers)
	OS_ELFIAMCU,		 // ELF (Standalone) + Intel MCU Architecture
	OS_EMSCRIPTEN,	 // Emscripten
	OS_FIRMWARE,		 // bare-metal
	OS_FREEBSD,			 // FreeBSD
	OS_FUSCHIA,			 // Fuschia
	OS_H2,					 // ???
	OS_HAIKU,				 // Haiku (prev. OpenBeOS)
	OS_HERMITCORE,	 // HermitCore
	OS_HURD,				 // GNU/Hurd; Not a serious operating system
	OS_IOS,					 // Apple iOS
	OS_KFREEBSD,		 // KFreeBSD
	OS_LINUX,				 // Linux
	OS_LITEOS,			 // Huawei LiteOS
	OS_LV2,					 // ???
	OS_MACOSX,			 // Apple macOS X
	OS_MANAGARM,		 // Managarm Microkernel-based OS
	OS_MESA3D,			 // Mesa3D
	OS_NETBSD,			 // NetBSD
	OS_NONE,				 // Standalone
	OS_NVCL,				 // ???
	OS_OPENCL,			 // OpenCL
	OS_PS4,					 // Sony Playstation 4
	OS_PS5,					 // Sony Playstation 5
	OS_QURT,				 // Qualcomm QuRT
	OS_RTEMS,				 // Real-Time Executive for Multiprocessor Systems
	OS_SERINITY,		 // SerenityOS
	OS_SHADERMODEL,	 // Shader Model
	OS_SOLARIS,			 // Oracle Solaris
	OS_SWITCH,			 // Nintendo Switch
	OS_TVOS,				 // Apple tvOS
	OS_UEFI,				 // UEFI
	OS_UNKNOWN,			 // ???
	OS_VULKAN,			 // Vulkan (GPU)
	OS_WASI_P1,			 // WebAssembly System Interface (Preview 1)
	OS_WASI_P2,			 // WebAssembly System Interface (Preview 2)
	OS_WASI_P3,			 // WebAssembly System Interface (Preview 3)
	OS_WASI,				 // WebAssembly System Interface
	OS_WATCHOS,			 // Apple watchOS
	OS_WINDOWS,			 // Windows
	OS_XROS,				 // Apple xrOS
	OS_Z_OS,				 // IBM z/OS
} operating_system_t;

typedef enum Environment {
	ENV_AMPLIFICATION,
	ENV_ANDROID, // android abi
	ENV_ANY_HIT,
	ENV_CALLABLE,
	ENV_CLOSEST_HIT,
	ENV_CODE16,
	ENV_COMPUTE,
	ENV_CORECLR,
	ENV_COSMOPOLITAN, // cosmopolitan-libc
	ENV_CYGNUS,
	ENV_DOMAIN,
	ENV_EABI,		 // embedded abi
	ENV_EABI_HF, // embedded abi + hf
	ENV_ELF,		 // standalone + elf
	ENV_GEOMETRY,
	ENV_GNU_ABI_64,
	ENV_GNU_ABI_N32,
	ENV_GNU_EABI,							 // glibc + embedded abi
	ENV_GNU_EABI_HF,					 // glibc + embedded abi + hf
	ENV_GNU_EABI_HF_TIME_T_64, // glibc + embedded abi + hf + 64-bit time_t
	ENV_GNU_EABI_TIME_T_64,		 // glibc + embedded abi + 64-bit time_t
	ENV_GNU_F32,
	ENV_GNU_F64,
	ENV_GNU,			 // glibc
	ENV_GNU_ILP32, // glibc + ilp32 programming model
	ENV_GNU_SF,
	ENV_GNU_TIME_T_64, // glibc + 64-bit time_t
	ENV_HULL,
	ENV_INTERSECTION,
	ENV_ITANIUM, // intel itanium abi
	ENV_LIBRARY,
	ENV_LLVM,
	ENV_MAC_ABI, // Apple Mac Catalyst
	ENV_MAVITIX, // mavitix-libc
	ENV_MESH,
	ENV_MINGW,
	ENV_MISS,
	ENV_MLIBC, // mlibc
	ENV_MSVC,	 // msvc
	ENV_MTIA,
	ENV_MUSL_ABI_64,
	ENV_MUSL_ABI_N32,
	ENV_MUSL_EABI_HF, // musl-libc + embedded abi + hf
	ENV_MUSL_EABI,		// musl-libc + embedded abi
	ENV_MUSL_F32,
	ENV_MUSL_ILP32, // musl-libc + ilp32 programming model
	ENV_MUSL,				// musl-libc
	ENV_MUSL_SF,
	ENV_MUSL_WALI,
	ENV_NEWLIB, // newlib-libc
	ENV_NONE,		// standalone
	ENV_OPENHOS,
	ENV_PAUTHTEST,
	ENV_PIXEL,
	ENV_RAY_GENERATION,
	ENV_ROOT_SIGNATURE,
	ENV_SIMULATOR, // apple simulator
	ENV_UCLIBC,		 // uclibc
	ENV_UNKNOWN,	 // ???
	ENV_VERTEX,
} environment_t;

typedef struct Tuple {
	architecture_t arch;
	vendor_t vendor;
	operating_system_t os;
	environment_t env;
	bool is_be;
} tuple_t;

tuple_t tuple_native(void);
inline
architecture_t tuple_arch_native(void);
inline
vendor_t tuple_vendor_native(void);
inline
operating_system_t tuple_os_native(void);
inline
environment_t tuple_env_native(void);
inline
bool tuple_is_be_native(void);

bool tuple_parse(tuple_t *dst, const char *str);
bool tuple_parse_gcc_progname(
		tuple_t *dst,
		const char **dst_progname,
		const char *progname
);

#endif
