#include "doctest/parts/public/matchers/approx.h"

#include <limits>

#ifndef __BORLANDC__ // See: https://github.com/doctest/doctest/pull/37
#include <cmath>
#else
#include <math.h>
#endif

DOCTEST_SUPPRESS_PRIVATE_WARNINGS_PUSH

namespace doctest {

Approx::Approx(double value)
    : m_epsilon(static_cast<double>(std::numeric_limits<float>::epsilon()) * 100), m_scale(1.0), m_value(value) {}

Approx Approx::operator()(double value) const {
    Approx approx(value);
    approx.epsilon(m_epsilon);
    approx.scale(m_scale);
    return approx;
}

Approx &Approx::epsilon(double newEpsilon) {
    m_epsilon = newEpsilon;
    return *this;
}
Approx &Approx::scale(double newScale) {
    m_scale = newScale;
    return *this;
}

bool operator==(double lhs, const Approx &rhs) {
    // Thanks to Richard Harris for his help refining this formula
    return std::fabs(lhs - rhs.m_value) <
           rhs.m_epsilon * (rhs.m_scale + std::fmax(std::fabs(lhs), std::fabs(rhs.m_value)));
}

bool operator==(const Approx &lhs, double rhs) {
    return operator==(rhs, lhs);
}

bool operator!=(double lhs, const Approx &rhs) {
    return !operator==(lhs, rhs);
}

bool operator!=(const Approx &lhs, double rhs) {
    return !operator==(rhs, lhs);
}

bool operator<=(double lhs, const Approx &rhs) {
    return lhs < rhs.m_value || lhs == rhs;
}

bool operator<=(const Approx &lhs, double rhs) {
    return lhs.m_value < rhs || lhs == rhs;
}

bool operator>=(double lhs, const Approx &rhs) {
    return lhs > rhs.m_value || lhs == rhs;
}

bool operator>=(const Approx &lhs, double rhs) {
    return lhs.m_value > rhs || lhs == rhs;
}

bool operator<(double lhs, const Approx &rhs) {
    return lhs < rhs.m_value && lhs != rhs;
}

bool operator<(const Approx &lhs, double rhs) {
    return lhs.m_value < rhs && lhs != rhs;
}

bool operator>(double lhs, const Approx &rhs) {
    return lhs > rhs.m_value && lhs != rhs;
}

bool operator>(const Approx &lhs, double rhs) {
    return lhs.m_value > rhs && lhs != rhs;
}

String toString(const Approx &in) {
    return "Approx( " + doctest::toString(in.m_value) + " )";
}

namespace detail {
template <typename F>
F defaultBasicApproxEpsilon();

template <>
inline float defaultBasicApproxEpsilon<float>() {
    return std::numeric_limits<float>::epsilon() * 100.0f;
}

template <>
inline double defaultBasicApproxEpsilon<double>() {
    return static_cast<double>(std::numeric_limits<float>::epsilon()) * 100.0;
}

template <>
inline long double defaultBasicApproxEpsilon<long double>() {
    return static_cast<long double>(std::numeric_limits<float>::epsilon()) * 100.0L;
}

template <typename F>
String basicApproxToString(const BasicApprox<F> &in) {
    return "Approx( " + doctest::toString(in.m_value) + " )";
}
} // namespace detail

template <typename F>
BasicApprox<F>::BasicApprox(F value)
    : m_epsilon(detail::defaultBasicApproxEpsilon<F>()), m_scale(F{1}), m_value(value) {}

template <typename F>
BasicApprox<F> BasicApprox<F>::operator()(F value) const {
    BasicApprox<F> approx(value);
    approx.epsilon(m_epsilon);
    approx.scale(m_scale);
    return approx;
}

template <typename F>
BasicApprox<F> &BasicApprox<F>::epsilon(F newEpsilon) {
    m_epsilon = newEpsilon;
    return *this;
}

template <typename F>
BasicApprox<F> &BasicApprox<F>::scale(F newScale) {
    m_scale = newScale;
    return *this;
}

template <typename F>
bool BasicApprox<F>::equals(F lhs) const {
    // Thanks to Richard Harris for his help refining this formula
    return std::fabs(lhs - m_value) < m_epsilon * (m_scale + std::fmax(std::fabs(lhs), std::fabs(m_value)));
}

template struct DOCTEST_INTERFACE_DEF BasicApprox<float>;
template struct DOCTEST_INTERFACE_DEF BasicApprox<double>;
template struct DOCTEST_INTERFACE_DEF BasicApprox<long double>;

String toString(const BasicApprox<float> &in) {
    return detail::basicApproxToString(in);
}

String toString(const BasicApprox<double> &in) {
    return detail::basicApproxToString(in);
}

String toString(const BasicApprox<long double> &in) {
    return detail::basicApproxToString(in);
}

} // namespace doctest

DOCTEST_SUPPRESS_PRIVATE_WARNINGS_POP
