#ifndef DOCTEST_PARTS_PUBLIC_MATCHERS_APPROX
#define DOCTEST_PARTS_PUBLIC_MATCHERS_APPROX

#include "doctest/parts/public/string.h"

DOCTEST_SUPPRESS_PUBLIC_WARNINGS_PUSH

namespace doctest {

struct DOCTEST_INTERFACE Approx {
    Approx(double value);

    Approx operator()(double value) const;

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
    template <typename T>
    explicit Approx(
        const T &value,
        typename detail::types::enable_if<std::is_constructible<double, T>::value>::type * = static_cast<T *>(nullptr)
    ) {
        *this = static_cast<double>(value);
    }
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    Approx &epsilon(double newEpsilon);

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
    template <typename T>
    typename std::enable_if<std::is_constructible<double, T>::value, Approx &>::type epsilon(const T &newEpsilon) {
        m_epsilon = static_cast<double>(newEpsilon);
        return *this;
    }
#endif //  DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    Approx &scale(double newScale);

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
    template <typename T>
    typename std::enable_if<std::is_constructible<double, T>::value, Approx &>::type scale(const T &newScale) {
        m_scale = static_cast<double>(newScale);
        return *this;
    }
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    // clang-format off
    DOCTEST_INTERFACE friend bool operator==(double lhs, const Approx &rhs);
    DOCTEST_INTERFACE friend bool operator==(const Approx &lhs, double rhs);
    DOCTEST_INTERFACE friend bool operator!=(double lhs, const Approx &rhs);
    DOCTEST_INTERFACE friend bool operator!=(const Approx &lhs, double rhs);
    DOCTEST_INTERFACE friend bool operator<=(double lhs, const Approx &rhs);
    DOCTEST_INTERFACE friend bool operator<=(const Approx &lhs, double rhs);
    DOCTEST_INTERFACE friend bool operator>=(double lhs, const Approx &rhs);
    DOCTEST_INTERFACE friend bool operator>=(const Approx &lhs, double rhs);
    DOCTEST_INTERFACE friend bool operator< (double lhs, const Approx &rhs);
    DOCTEST_INTERFACE friend bool operator< (const Approx &lhs, double rhs);
    DOCTEST_INTERFACE friend bool operator> (double lhs, const Approx &rhs);
    DOCTEST_INTERFACE friend bool operator> (const Approx &lhs, double rhs);
    // clang-format on

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
#define DOCTEST_APPROX_PREFIX                                                                                          \
    template <typename T>                                                                                              \
    friend typename std::enable_if<std::is_constructible<double, T>::value, bool>::type

    // clang-format off
    DOCTEST_APPROX_PREFIX operator==(const T &lhs, const Approx &rhs) { return operator==(static_cast<double>(lhs), rhs); }
    DOCTEST_APPROX_PREFIX operator==(const Approx &lhs, const T &rhs) { return operator==(rhs, lhs); }
    DOCTEST_APPROX_PREFIX operator!=(const T &lhs, const Approx &rhs) { return !operator==(lhs, rhs); }
    DOCTEST_APPROX_PREFIX operator!=(const Approx &lhs, const T &rhs) { return !operator==(rhs, lhs); }
    DOCTEST_APPROX_PREFIX operator<=(const T &lhs, const Approx &rhs) { return static_cast<double>(lhs) < rhs.m_value || lhs == rhs; }
    DOCTEST_APPROX_PREFIX operator<=(const Approx &lhs, const T &rhs) { return lhs.m_value < static_cast<double>(rhs) || lhs == rhs; }
    DOCTEST_APPROX_PREFIX operator>=(const T &lhs, const Approx &rhs) { return static_cast<double>(lhs) > rhs.m_value || lhs == rhs; }
    DOCTEST_APPROX_PREFIX operator>=(const Approx &lhs, const T &rhs) { return lhs.m_value > static_cast<double>(rhs) || lhs == rhs; }
    DOCTEST_APPROX_PREFIX operator< (const T &lhs, const Approx &rhs) { return static_cast<double>(lhs) < rhs.m_value && lhs != rhs; }
    DOCTEST_APPROX_PREFIX operator< (const Approx &lhs, const T &rhs) { return lhs.m_value < static_cast<double>(rhs) && lhs != rhs; }
    DOCTEST_APPROX_PREFIX operator> (const T &lhs, const Approx &rhs) { return static_cast<double>(lhs) > rhs.m_value && lhs != rhs; }
    DOCTEST_APPROX_PREFIX operator> (const Approx &lhs, const T &rhs) { return lhs.m_value > static_cast<double>(rhs) && lhs != rhs; }
    // clang-format off
#undef DOCTEST_APPROX_PREFIX
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    double m_epsilon;
    double m_scale;
    double m_value;
};

DOCTEST_INTERFACE String toString(const Approx &in);

template <typename F>
struct DOCTEST_INTERFACE_DECL BasicApprox {
#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
    static_assert(
        std::is_same<F, float>::value || std::is_same<F, double>::value || std::is_same<F, long double>::value,
        "BasicApprox requires float, double, or long double"
    );
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    BasicApprox(F value);

    BasicApprox operator()(F value) const;

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
    template <typename T>
    explicit BasicApprox(
        const T &value,
        typename detail::types::enable_if<std::is_constructible<F, T>::value>::type * = static_cast<T *>(nullptr)
    ) {
        *this = BasicApprox(static_cast<F>(value));
    }
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    BasicApprox &epsilon(F newEpsilon);

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
    template <typename T>
    typename std::enable_if<std::is_constructible<F, T>::value, BasicApprox &>::type epsilon(const T &newEpsilon) {
        m_epsilon = static_cast<F>(newEpsilon);
        return *this;
    }
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    BasicApprox &scale(F newScale);

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
    template <typename T>
    typename std::enable_if<std::is_constructible<F, T>::value, BasicApprox &>::type scale(const T &newScale) {
        m_scale = static_cast<F>(newScale);
        return *this;
    }
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    bool equals(F lhs) const;

    // clang-format off
    friend bool operator==(F lhs, const BasicApprox &rhs) { return rhs.equals(lhs); }
    friend bool operator==(const BasicApprox &lhs, F rhs) { return lhs.equals(rhs); }
    friend bool operator!=(F lhs, const BasicApprox &rhs) { return !rhs.equals(lhs); }
    friend bool operator!=(const BasicApprox &lhs, F rhs) { return !lhs.equals(rhs); }
    friend bool operator<=(F lhs, const BasicApprox &rhs) { return lhs < rhs.m_value || rhs.equals(lhs); }
    friend bool operator<=(const BasicApprox &lhs, F rhs) { return lhs.m_value < rhs || lhs.equals(rhs); }
    friend bool operator>=(F lhs, const BasicApprox &rhs) { return lhs > rhs.m_value || rhs.equals(lhs); }
    friend bool operator>=(const BasicApprox &lhs, F rhs) { return lhs.m_value > rhs || lhs.equals(rhs); }
    friend bool operator< (F lhs, const BasicApprox &rhs) { return lhs < rhs.m_value && !rhs.equals(lhs); }
    friend bool operator< (const BasicApprox &lhs, F rhs) { return lhs.m_value < rhs && !lhs.equals(rhs); }
    friend bool operator> (F lhs, const BasicApprox &rhs) { return lhs > rhs.m_value && !rhs.equals(lhs); }
    friend bool operator> (const BasicApprox &lhs, F rhs) { return lhs.m_value > rhs && !lhs.equals(rhs); }
    // clang-format on

#ifdef DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS
#define DOCTEST_BASIC_APPROX_PREFIX                                                                                    \
    template <typename T>                                                                                              \
    friend typename std::enable_if<std::is_constructible<F, T>::value, bool>::type

    // clang-format off
    DOCTEST_BASIC_APPROX_PREFIX operator==(const T &lhs, const BasicApprox &rhs) { return rhs.equals(static_cast<F>(lhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator==(const BasicApprox &lhs, const T &rhs) { return lhs.equals(static_cast<F>(rhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator!=(const T &lhs, const BasicApprox &rhs) { return !rhs.equals(static_cast<F>(lhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator!=(const BasicApprox &lhs, const T &rhs) { return !lhs.equals(static_cast<F>(rhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator<=(const T &lhs, const BasicApprox &rhs) { return static_cast<F>(lhs) < rhs.m_value || rhs.equals(static_cast<F>(lhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator<=(const BasicApprox &lhs, const T &rhs) { return lhs.m_value < static_cast<F>(rhs) || lhs.equals(static_cast<F>(rhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator>=(const T &lhs, const BasicApprox &rhs) { return static_cast<F>(lhs) > rhs.m_value || rhs.equals(static_cast<F>(lhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator>=(const BasicApprox &lhs, const T &rhs) { return lhs.m_value > static_cast<F>(rhs) || lhs.equals(static_cast<F>(rhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator< (const T &lhs, const BasicApprox &rhs) { return static_cast<F>(lhs) < rhs.m_value && !rhs.equals(static_cast<F>(lhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator< (const BasicApprox &lhs, const T &rhs) { return lhs.m_value < static_cast<F>(rhs) && !lhs.equals(static_cast<F>(rhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator> (const T &lhs, const BasicApprox &rhs) { return static_cast<F>(lhs) > rhs.m_value && !rhs.equals(static_cast<F>(lhs)); }
    DOCTEST_BASIC_APPROX_PREFIX operator> (const BasicApprox &lhs, const T &rhs) { return lhs.m_value > static_cast<F>(rhs) && !lhs.equals(static_cast<F>(rhs)); }
    // clang-format on
#undef DOCTEST_BASIC_APPROX_PREFIX
#endif // DOCTEST_CONFIG_INCLUDE_TYPE_TRAITS

    F m_epsilon;
    F m_scale;
    F m_value;
};

#ifndef __MINGW32__
extern template struct DOCTEST_INTERFACE_DECL BasicApprox<float>;
extern template struct DOCTEST_INTERFACE_DECL BasicApprox<double>;
extern template struct DOCTEST_INTERFACE_DECL BasicApprox<long double>;
#endif

DOCTEST_INTERFACE String toString(const BasicApprox<float> &in);
DOCTEST_INTERFACE String toString(const BasicApprox<double> &in);
DOCTEST_INTERFACE String toString(const BasicApprox<long double> &in);

} // namespace doctest

DOCTEST_SUPPRESS_PUBLIC_WARNINGS_POP

#endif // DOCTEST_PARTS_PUBLIC_MATCHERS_APPROX
