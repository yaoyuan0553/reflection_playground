# Toolchain file for the bloomberg/clang-p2996 experimental fork.
#
# Usage:
#   cmake -B build -DCMAKE_TOOLCHAIN_FILE=cmake/toolchain-clang-p2996.cmake \
#         -DCLANG_P2996_ROOT=/path/to/clang-p2996/install
#
# Or set CLANG_P2996_ROOT via a CMakePresets.json cacheVariable.

set(CLANG_P2996_ROOT "" CACHE PATH "Install prefix of the clang-p2996 fork")

if(NOT CLANG_P2996_ROOT)
    message(FATAL_ERROR
        "CLANG_P2996_ROOT is not set.\n"
        "Point it at the install directory of the bloomberg/clang-p2996 fork:\n"
        "  cmake ... -DCLANG_P2996_ROOT=/path/to/clang-p2996/install")
endif()

set(CMAKE_C_COMPILER   "${CLANG_P2996_ROOT}/bin/clang"   CACHE FILEPATH "C compiler")
set(CMAKE_CXX_COMPILER "${CLANG_P2996_ROOT}/bin/clang++" CACHE FILEPATH "C++ compiler")

# libc++ from the fork ships alongside the compiler; wire up include/link paths.
set(LIBCXX_INCLUDE "${CLANG_P2996_ROOT}/include/c++/v1")

# The arch-specific directory may not exist on all builds; guard against it.
set(LIBCXX_ARCH_INCLUDE
    "${CLANG_P2996_ROOT}/include/x86_64-unknown-linux-gnu/c++/v1")

set(CMAKE_CXX_FLAGS_INIT
    "-stdlib=libc++ -I${LIBCXX_INCLUDE} -I${LIBCXX_ARCH_INCLUDE}")

set(CMAKE_EXE_LINKER_FLAGS_INIT
    "-stdlib=libc++ -Wl,-rpath,${CLANG_P2996_ROOT}/lib/x86_64-unknown-linux-gnu")
