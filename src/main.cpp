// C++26 Static Reflection — Hello World
//
// Demonstrates core P2996 reflection features:
//   ^T              — reflect a type/entity into a std::meta::info value
//   [:r:]           — splice a reflection back into source
//   std::meta::*    — compile-time introspection API
//
// Build with the bloomberg/clang-p2996 fork:
//   clang++ -std=c++26 -freflection -stdlib=libc++ src/main.cpp -o
//   hello_reflection
//
// Or via CMake (set CLANG_P2996_ROOT first):
//   cmake -B build/debug --preset debug -DCLANG_P2996_ROOT=/path/to/clang-p2996
//   cmake --build build/debug

#include <concepts>
#include <cstddef>
#include <format>
#include <meta>
#include <print>
#include <ranges>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>

// ---------------------------------------------------------------------------
// Types to introspect
// ---------------------------------------------------------------------------

namespace anno {

constexpr struct _struct_formatter {
} struct_formatter;

struct[[= struct_formatter]] Help {
    // struct Help {
    std::string_view msg;
};

struct[[= struct_formatter]] Option {
    bool value;
};

} // namespace anno

template <typename T> consteval bool is_class_struct_formatter_annotated() {
    if (!std::meta::is_class_type(^^T)) {
        return false;
    }
    for (auto annotation :
         std::meta::annotations_of_with_type(^^T, ^^anno::_struct_formatter)) {
        return true;
    }
    return false;
}

template <typename T>
concept FormattableStruct = is_class_struct_formatter_annotated<T>();

template <typename T> consteval size_t compute_format_str_len() {
    // T{{field1={},field2={}}}
    // T
    size_t len = std::meta::display_string_of(^^T).length();
    // {{
    len += 2;
    size_t inside = 0;
    for (auto field : std::meta::nonstatic_data_members_of(
             ^^T, std::meta::access_context::current())) {
        // field
        inside += std::meta::identifier_of(field).length();
        // ={},
        inside += 4;
    }
    if (inside) {
        len += inside - 1;
    }
    // }}
    len += 2;
    return len;
}

// anno::Option{{value={}}}
static_assert(compute_format_str_len<anno::Option>() == 24);

template <typename T> consteval auto format_custom_struct() {
    constexpr size_t len = compute_format_str_len<T>();

    std::array<char, len> str{};
    size_t i = 0;
    for (char c : std::meta::display_string_of(^^T)) {
        str[i++] = c;
    }
    str[i++] = '{';
    str[i++] = '{';

    auto prev = i;

    for (auto field : std::meta::nonstatic_data_members_of(
             ^^T, std::meta::access_context::current())) {
        // field
        for (char c : std::meta::identifier_of(field)) {
            str[i++] = c;
        }
        // ={},
        str[i++] = '=';
        str[i++] = '{';
        str[i++] = '}';
        str[i++] = ',';
    }
    if (prev != i) {
        --i;
    }
    str[i++] = '}';
    str[i++] = '}';

    return str;
}

template <FormattableStruct T> struct std::formatter<T> {
    constexpr auto parse(std::format_parse_context &ctx) { return ctx.begin(); }

    auto format(const T &obj, std::format_context &ctx) const {
        static constexpr auto fmt_arr = format_custom_struct<T>();
        static constexpr std::string_view fmt_str(fmt_arr.data(),
                                                  fmt_arr.size());

        // template for (constexpr auto field : std::define_static_array(
        //                   std::meta::nonstatic_data_members_of(
        //                       ^^T, std::meta::access_context::current()))) {}
        // return std::format_to(ctx.out(), fmt_str, obj.value);

        // auto out = ctx.out();

        constexpr auto access = std::meta::access_context::current();

        constexpr std::size_t N = nonstatic_data_members_of(^^T, access).size();
        constexpr auto members = std::define_static_array(
            std::meta::nonstatic_data_members_of(^^T, access));

        constexpr auto indices = [] {
            std::array<int, N> indices;
            for (int i = 0; i < N; ++i) {
                indices[i] = i;
            }
            // std::ranges::views::iota(indices, 0);
            return indices;
        }();

        static constexpr auto [... Is] = indices;
        return std::format_to(ctx.out(), fmt_str, obj.[:members[Is]:]...);
    }
};

// template <> struct std::formatter<anno::Option> {
//     constexpr auto parse(std::format_parse_context &ctx) { return
//     ctx.begin(); }

//     auto format(const anno::Option &obj, std::format_context &ctx) const {
//         // return std::format_to(ctx.out(), "Option{{value={}}}", obj.value);
//         // return std::format_to(ctx.out(), str_view(), obj.value);
//         static constexpr auto fmt_arr = format_custom_struct<anno::Option>();
//         static constexpr std::string_view fmt_str(fmt_arr.data(),
//                                                   fmt_arr.size());

//         return std::format_to(ctx.out(), fmt_str, obj.value);
//     }
// };

struct Point {
    int x;
    int y;
    double z;
};

enum class[[= 123]] Color { Red, Green, Blue, Alpha };

namespace foo {
// class[[= Help("whatever")]] Foo {};
class[[= anno::Option(false)]] Foo {};

template <typename T, typename U> class TmplCls {};

template <typename T> using AliasCls = TmplCls<T, int>;
} // namespace foo

// ---------------------------------------------------------------------------
// Compile-time assertions — these are verified at compile time, not runtime.
// If they fail the program does not compile.
// ---------------------------------------------------------------------------

static_assert(std::meta::is_type(^^Point));
static_assert(std::meta::is_class_type(^^Point));
static_assert(!std::meta::is_enum_type(^^Point));

static_assert(std::meta::is_enum_type(^^Color));
static_assert(!std::meta::is_class_type(^^Color));

static_assert(std::meta::nonstatic_data_members_of(
                  ^^Point, std::meta::access_context::current())
                  .size() == 3);
static_assert(std::meta::enumerators_of(^^Color).size() == 4);

// ---------------------------------------------------------------------------
// A consteval helper: extract a type's name at compile time as string_view.
// ---------------------------------------------------------------------------

template <typename T> consteval std::string_view type_name() {
    return std::meta::display_string_of(^^T);
}

template <typename T> consteval auto annotation_types() {
    for (auto annotation : std::meta::annotations_of(^^T)) {
        return std::meta::display_string_of(std::meta::type_of(annotation));
    }
    return std::string_view{};
}

template <typename T, typename A> consteval A annotation_vals() {
    for (auto annotation : std::meta::annotations_of_with_type(^^T, ^^A)) {
        return std::meta::extract<A>(annotation);
    }
    return A{};
}

// ---------------------------------------------------------------------------
int main() {
    std::print("=== C++26 Static Reflection ===\n");
    std::println("typename of Color: {}", type_name<Color>());
    std::println("typename of foo::Foo: {}", type_name<foo::Foo>());
    //   std::println("typename of foo::TmplCls: {}",
    //   type_name<foo::TmplCls>()); std::println("typename of foo::AliasCls:
    //   {}", type_name<foo::AliasCls>());
    std::println("typename of foo::TmplCls: {}",
                 type_name<foo::TmplCls<std::string, int64_t>>());
    std::println("typename of foo::AliasCls: {}",
                 type_name<foo::AliasCls<double>>());

    std::println("\n-- Type Splice --");
    typename[:^^Point:] p{.x = 10, .y = 20, .z = 3.14};
    std::println("  Spliced Point: ({}, {}, {})", p.x, p.y, p.z);

    std::println("\n-- Variable Reflection --");
    int answer = 42;
    constexpr auto r_answer = ^^answer;
    std::println("  name_of(^^answer) = {}",
                 std::meta::display_string_of(r_answer));
    std::println("  is_variable      = {}", std::meta::is_variable(r_answer));

    std::println("\n-- Annotations --");
    std::println("  annotation types of Color: {}", annotation_types<Color>());

    std::println("  annotation types of foo::Foo: {}",
                 annotation_types<foo::Foo>());

    std::println("  annotation vals of Color: {}",
                 annotation_vals<Color, int>());
    std::println("  annotation vals of Color: {}",
                 annotation_vals<foo::Foo, anno::Option>());
    {
        anno::Help x{"haha"};
        std::println("  Help: {}", x);
    }

    return 0;
}
