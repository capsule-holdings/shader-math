// Vector types of both language namespaces.
//   detail::fvec<N, T, Lg> is one template for both languages; Lg is the
//   language tag (hlsl::lang_tag / glsl::lang_tag), so hlsl::float3 and
//   glsl::vec3 are distinct types with the same layout and arithmetic.
//   The tag also makes the language namespace an associated namespace: a
//   language's operators and functions are found by ADL on its own vectors
//   only. Conversion between the languages is explicit.
//   bvec<N, Lg> is the comparison-result type (mask register, no arithmetic);
//   it is shared by float and half vectors (half comparisons widen to f32).
// Full swizzle support via proxy members (read: implicit conversion,
// write: constrained operator=; duplicate/out-of-range writes do not compile).
// Storage is always a 4-lane register. Lanes >= N are unspecified (splats,
// scalar operands and division leave arbitrary values, NaN included), so
// every operation must read lanes [0, N) only (tests/test_pad_lanes.cpp).
#pragma once

#include <cmath>
#include <concepts>
#include <cstdint>
#include <cstring>
#include <initializer_list>
#include <limits>
#include <type_traits>

#include "simd.hpp"

#if defined(min) || defined(max)
#  error "shader-math: min/max are defined as macros (windows.h?); define NOMINMAX first"
#endif

#define SHADER_MATH_VECTOR_PARTS 1
#include "detail/vec_base.hpp"
#include "detail/swizzle.hpp"
#include "detail/fvec.hpp"
#include "detail/vec_traits.hpp"
#include "detail/vec_operators.hpp"
#include "detail/vec_functions.hpp"
#include "detail/vec_transcendental.hpp"
#include "detail/vec_bits.hpp"
#include "detail/bvec.hpp"
#include "detail/scalar_args.hpp"
#undef SHADER_MATH_VECTOR_PARTS

namespace shader_math {
namespace detail {

// compile-time loop helper (used by matrix code)
template <int NN, int I = 0, class F>
SHADER_MATH_INLINE void unroll(F&& f) {
    if constexpr (I < NN) {
        f.template operator()<I>();
        unroll<NN, I + 1>(f);
    }
}

// The variable that stands in for an lvalue in ext::ref
template <class S>
struct ref_value {
    using type = typename scalar_value<S>::type;
};
template <class S>
    requires VecLike<S>
struct ref_value<S> {
    using type = vec_t<S>;
};
template <class S>
    requires(bvec_size_v<S> >= 2)
struct ref_value<S> {
    using type = bvec<bvec_size_v<S>, bvec_lang_t<S>>;
};
template <int N, int I, class Lg>
struct ref_value<bswz<N, I, Lg>> {
    using type = bool;
};

template <class S>
class ref_arg {
public:
    using value_type = typename ref_value<S>::type;
    SHADER_MATH_INLINE explicit ref_arg(S& s) : target_(s), value_(static_cast<value_type>(s)) {}
    ref_arg(const ref_arg&) = delete;
    ref_arg& operator=(const ref_arg&) = delete;
    SHADER_MATH_INLINE ~ref_arg() { target_ = value_; }
    SHADER_MATH_INLINE operator value_type&() && { return value_; }
    // `inout float` and `inout double` between the syntax headers
    template <class F>
        requires(is_shader_scalar_v<F> && std::is_same_v<value_type, typename scalar_value<F>::type>)
    SHADER_MATH_INLINE operator F&() && {
        return reinterpret_cast<F&>(value_);
    }

private:
    S& target_;
    value_type value_;
};

}  // namespace detail

// ---- extensions: in neither language ----------------------------------------
namespace ext {

// skin(ext::ref(v.xyz)): passes a swizzle or a component to a C++ function
// that takes `float3& p`, where a shader has `inout float3 p`. The function gets
// a copy, which is written back at the end of the full expression.
template <class S>
    requires(!std::is_const_v<S> &&
             std::is_assignable_v<S&, const typename detail::ref_value<S>::type&>)
[[nodiscard]] SHADER_MATH_INLINE detail::ref_arg<S> ref(S& s) {
    return detail::ref_arg<S>(s);
}

// Writes the N components of a vector or a swizzle to p[0] .. p[N - 1].
template <class V>
    requires detail::VecLike<V>
SHADER_MATH_INLINE void store(const V& v, detail::vec_elem_t<V>* p) {
    using T = detail::vec_elem_t<V>;
    T t[4];
    detail::vops<T>::store4(detail::to_vec(v).q_, t);
    for (int i = 0; i < detail::vec_size_v<V>; ++i) p[i] = t[i];
}

}  // namespace ext
}  // namespace shader_math
