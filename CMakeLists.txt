cmake_minimum_required(VERSION 3.25)

project(reflection_test
    VERSION 0.1.0
    DESCRIPTION "C++26 Static Reflection (P2996) Experiments"
    LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hello_reflection
    src/main.cpp
)

# Flags required for the bloomberg/clang-p2996 experimental fork.
# -freflection        : enables core P2996 reflection support
# -freflection-latest : additionally enables expansion statements (P1306),
#                       parameter reflection (P3096), annotations (P3394), etc.
target_compile_options(hello_reflection PRIVATE
    -freflection
)

# we use gcc trunk
# clang-p2996 requires its own libc++ which includes the <meta> header.
# target_compile_options(hello_reflection PRIVATE -stdlib=libc++)
# target_link_options(hello_reflection PRIVATE -stdlib=libc++)
