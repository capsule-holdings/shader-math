// Reads the digits of a shader literal whose suffix C++ does not have
// (1.5h, 7us). The suffixes are numeric literal operator templates, not
// operators that take a long double: next to `using namespace
// std::chrono_literals`, C++ then takes chrono's 1.5h instead of finding the
// two ambiguous.
#pragma once

#include <limits>

namespace shader_math {
namespace detail {

template <char... Cs>
struct literal {
    static constexpr char text[] = {Cs..., '\0'};
    static constexpr bool hex = text[0] == '0' && (text[1] == 'x' || text[1] == 'X');

    static constexpr bool find_float() {
        for (const char c : text) {
            if (c == '.' || c == 'p' || c == 'P' || (!hex && (c == 'e' || c == 'E'))) {
                return true;
            }
        }
        return false;
    }
    static constexpr bool is_float = find_float() && !hex;
    static constexpr bool is_int = !find_float();

    static constexpr unsigned long long read_int() {
        const unsigned base = hex ? 16u : text[0] == '0' ? 8u : 10u;
        unsigned long long v = 0;
        for (const char* p = text + (hex ? 2 : 0); *p != '\0'; ++p) {
            if (*p != '\'') {
                const int digit = *p <= '9' ? *p - '0' : (*p | 0x20) - 'a' + 10;
                // more digits than fit stay at the largest value (no 16-bit one)
                const unsigned long long d = static_cast<unsigned long long>(digit);
                const unsigned long long most = std::numeric_limits<unsigned long long>::max();
                v = v > (most - d) / base ? most : v * base + d;
            }
        }
        return v;
    }
    // what GLSL allows for the 16-bit suffixes, 40000s included
    static constexpr bool is_uint16 = is_int && read_int() <= 0xFFFFu;

    // Exact digits times or divided by a power of ten: rounded once for up to
    // 15 digits and |exponent| <= 22
    static constexpr double read_float() {
        unsigned long long digits = 0;
        int exponent = 0;
        bool fraction = false;
        const char* p = text;
        for (; *p != '\0' && *p != 'e' && *p != 'E'; ++p) {
            if (*p == '.') {
                fraction = true;
            } else if (*p != '\'') {
                const bool fits = digits < 100000000000000000ull;
                if (fits) {
                    digits = digits * 10 + static_cast<unsigned long long>(*p - '0');
                }
                exponent += (fits ? 0 : 1) - (fraction ? 1 : 0);
            }
        }
        if (*p != '\0') {
            ++p;
            const bool negative = *p == '-';
            if (*p == '-' || *p == '+') {
                ++p;
            }
            int e = 0;
            for (; *p != '\0'; ++p) {
                if (*p != '\'' && e < 1000) {
                    e = e * 10 + (*p - '0');
                }
            }
            exponent += negative ? -e : e;
        }
        double scale = 1.0;
        const double limit = std::numeric_limits<double>::max() / 1e10;
        for (int i = exponent < 0 ? -exponent : exponent; i > 0 && scale < limit; --i) {
            scale *= 10.0;
        }
        const double v = static_cast<double>(digits);
        return exponent < 0 ? v / scale : v * scale;
    }
};

// A concept, so that the syntax headers can prefer their own 0.5h
template <char... Cs>
concept FloatLiteral = literal<Cs...>::is_float;
template <char... Cs>
concept ShaderFloatLiteral = FloatLiteral<Cs...> && (sizeof...(Cs) > 0);

}  // namespace detail
}  // namespace shader_math

// The language reserves suffixes without a leading underscore for the standard
// library, and compilers warn where one is declared
#if defined(_MSC_VER) && !defined(__clang__)
#  define SHADER_MATH_LITERALS_BEGIN __pragma(warning(push)) __pragma(warning(disable : 4455))
#  define SHADER_MATH_LITERALS_END __pragma(warning(pop))
#elif defined(__clang__)
#  define SHADER_MATH_LITERALS_BEGIN    \
    _Pragma("clang diagnostic push") _Pragma("clang diagnostic ignored \"-Wuser-defined-literals\"")
#  define SHADER_MATH_LITERALS_END _Pragma("clang diagnostic pop")
#else
#  define SHADER_MATH_LITERALS_BEGIN    \
    _Pragma("GCC diagnostic push") _Pragma("GCC diagnostic ignored \"-Wliteral-suffix\"")
#  define SHADER_MATH_LITERALS_END _Pragma("GCC diagnostic pop")
#endif
