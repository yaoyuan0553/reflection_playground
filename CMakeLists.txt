cmake_minimum_required(VERSION 3.25)

project(reflection_test
    VERSION 0.1.0
    DESCRIPTION "C++26 Static Reflection Experiments"
    LANGUAGES CXX)

cmake_path(GET CMAKE_CXX_COMPILER PARENT_PATH CMAKE_CXX_COMPILER_PARENT_PATH)
cmake_path(GET CMAKE_CXX_COMPILER_PARENT_PATH PARENT_PATH CMAKE_CXX_COMPILER_ROOT_PATH)

message(STATUS "CMAKE_CXX_COMPILER_ROOT_PATH: ${CMAKE_CXX_COMPILER_ROOT_PATH}")

# set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(hello_reflection
    src/main.cpp
)

# Flags required for the bloomberg/clang-p2996 experimental fork.
# -freflection        : enables core P2996 reflection support
# -freflection-latest : additionally enables expansion statements (P1306),
# parameter reflection (P3096), annotations (P3394), etc.
# gcc flag
target_compile_options(hello_reflection PRIVATE

    # -std=c++26
    -freflection
)

target_compile_features(hello_reflection PRIVATE cxx_std_26)

target_compile_definitions(hello_reflection PRIVATE __glibcxx_reflection=202506)

# set_property(TARGET hello_reflection PROPERTY CXX_STANDARD 26)

# target_link_directories(hello_reflection PRIVATE "${CMAKE_CXX_COMPILER_ROOT_PATH}/lib64")

# we use gcc trunk
# clang-p2996 requires its own libc++ which includes the <meta> header.
# target_compile_options(hello_reflection PRIVATE -stdlib=libc++)
# target_link_options(hello_reflection PRIVATE -stdlib=libc++)
