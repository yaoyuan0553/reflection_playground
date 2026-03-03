// C++26 Static Reflection — Hello World
//
// Demonstrates core P2996 reflection features:
//   ^T              — reflect a type/entity into a std::meta::info value
//   [:r:]           — splice a reflection back into source
//   std::meta::*    — compile-time introspection API
//
// Build with the bloomberg/clang-p2996 fork:
//   clang++ -std=c++26 -freflection -stdlib=libc++ src/main.cpp -o hello_reflection
//
// Or via CMake (set CLANG_P2996_ROOT first):
//   cmake -B build/debug --preset debug -DCLANG_P2996_ROOT=/path/to/clang-p2996
//   cmake --build build/debug

#include <meta>
#include <print>
#include <string_view>

// ---------------------------------------------------------------------------
// Types to introspect
// ---------------------------------------------------------------------------

struct Point {
    int    x;
    int    y;
    double z;
};

enum class Color { Red, Green, Blue, Alpha };

// ---------------------------------------------------------------------------
// Compile-time assertions — these are verified at compile time, not runtime.
// If they fail the program does not compile.
// ---------------------------------------------------------------------------

static_assert(std::meta::is_type(^Point));
static_assert(std::meta::is_class(^Point));
static_assert(!std::meta::is_enum(^Point));

static_assert(std::meta::is_enum(^Color));
static_assert(!std::meta::is_class(^Color));

static_assert(std::meta::nonstatic_data_members_of(^Point).size() == 3);
static_assert(std::meta::enumerators_of(^Color).size() == 4);

// ---------------------------------------------------------------------------
// A consteval helper: extract a type's name at compile time as string_view.
// ---------------------------------------------------------------------------

template<typename T>
consteval std::string_view type_name() {
    return std::meta::name_of(^T);
}

// ---------------------------------------------------------------------------
// main
// ---------------------------------------------------------------------------

int main() {
    std::println("=== C++26 Static Reflection (P2996) ===");

    // 1. Type name reflection
    std::println("\n-- Type Name Reflection --");
    std::println("  name_of(^Point)  = {}", std::meta::name_of(^Point));
    std::println("  name_of(^Color)  = {}", std::meta::name_of(^Color));
    std::println("  name_of(^int)    = {}", std::meta::name_of(^int));
    std::println("  name_of(^double) = {}", std::meta::name_of(^double));
    std::println("  type_name<Point>() = {}", type_name<Point>());

    // 2. Member and enumerator counts (computed entirely at compile time)
    std::println("\n-- Compile-Time Counts --");
    constexpr auto point_members    = std::meta::nonstatic_data_members_of(^Point);
    constexpr auto color_enumerators = std::meta::enumerators_of(^Color);
    std::println("  Point non-static data members : {}", point_members.size());
    std::println("  Color enumerators             : {}", color_enumerators.size());

    // 3. Reflection predicates
    std::println("\n-- Reflection Predicates --");
    std::println("  is_type (^Point)  = {}", std::meta::is_type(^Point));
    std::println("  is_class(^Point)  = {}", std::meta::is_class(^Point));
    std::println("  is_enum (^Color)  = {}", std::meta::is_enum(^Color));
    std::println("  is_enum (^Point)  = {}", std::meta::is_enum(^Point));

    // 4. Type splice: use a reflection to declare a variable of the reflected type.
    //    `typename[:^Point:]` splices the reflection of Point back as a type
    //    expression — equivalent to writing `Point` directly.
    std::println("\n-- Type Splice --");
    typename[:^Point:] p{.x = 10, .y = 20, .z = 3.14};
    std::println("  Spliced Point: ({}, {}, {})", p.x, p.y, p.z);

    // 5. Reflect on a local variable
    std::println("\n-- Variable Reflection --");
    int answer = 42;
    constexpr auto r_answer = ^answer;
    std::println("  name_of(^answer) = {}", std::meta::name_of(r_answer));
    std::println("  is_variable      = {}", std::meta::is_variable(r_answer));

    std::println("\nAll static assertions passed at compile time.");
    return 0;
}
