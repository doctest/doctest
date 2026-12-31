// NOLINTBEGIN(clang-analyzer-unix.Malloc)
#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <doctest/doctest.h>
#include <new>
#include <string>
#include <utility>

namespace {

/** @brief String utilities */
namespace string {

/** @return a string consisting of @ref n @ref c chars */
inline doctest::String replicate(std::size_t n, char c) {
    auto buffer = std::string(n, c);
    return doctest::String(buffer.c_str());
}

/** Determines the address of the actual string content */
inline const void *data_address(const doctest::String &s) {
    return reinterpret_cast<const void *>(s.c_str()); // NOLINT
}

/**
 * Determines if the String object is on the stack,
 * i.e. the private String::isOnStack method would return true
 * This is mostly to check we're hitting small-string optimizations
 */
inline bool is_on_stack(const doctest::String &s) {
    return reinterpret_cast<const void *>(&s) == data_address(s); // NOLINT
}

/** Convenience alias for !is_on_stack */
inline bool is_on_heap(const doctest::String &s) {
    return !is_on_stack(s);
}

} // namespace string

/** @brief Allocator control */
namespace alloc {

/** @brief Whether the next allocation should fail */
static bool fail = false;

/** @brief Acquire/release guard around @ref fail */
class guard {
public:
    /** @brief Unconditionally sets @ref fail */
    inline guard() noexcept {
        fail = true;
    }

    /** @brief Unconditionally unsets @ref fail */
    inline ~guard() noexcept {
        fail = false;
    }
};

/** @brief Runs the given @ref fn with all allocations configured to fail */
template <typename Fn>
auto with_failure(Fn &&fn) -> decltype(std::forward<Fn>(fn)()) {
    guard g{};
    return fn();
}

} // namespace alloc
} // namespace

DOCTEST_CLANG_SUPPRESS_WARNING_WITH_PUSH("-Wmismatched-new-delete")

DOCTEST_GCC_SUPPRESS_WARNING_PUSH
#if DOCTEST_GCC >= DOCTEST_COMPILER(11, 0, 0)
DOCTEST_GCC_SUPPRESS_WARNING("-Wmismatched-new-delete")
#endif

void *operator new(std::size_t size) {
    if (alloc::fail) {
        throw std::bad_alloc();
    }

    auto *ptr = std::malloc((size == 0u) ? 1u : size);
    if (ptr == nullptr) {
        throw std::bad_alloc();
    }

    return ptr;
}

void *operator new[](std::size_t size) {
    return ::operator new(size);
}

void operator delete(void *ptr) noexcept {
    std::free(ptr);
}

void operator delete[](void *ptr) noexcept {
    std::free(ptr);
}

DOCTEST_CLANG_SUPPRESS_WARNING_POP
DOCTEST_GCC_SUPPRESS_WARNING_POP

TEST_CASE("Failed operator-assignment of a heap-allocated string is strongly exception safe") {
    constexpr auto size = 24u;

    auto x = string::replicate(size, 'x');
    auto *ptr = x.c_str();
    auto capacity = x.capacity();
    REQUIRE(string::is_on_heap(x));

    // NOTE: We need to ensure only one allocation occurs within `alloc::with_failure`
    //       This means extracting out any temporaries we need, and performing assertions outside of the lambda
    auto literal = string::replicate(size, 'y');
    auto threw = alloc::with_failure([&] {
        try {
            x = literal;
        } catch (const std::bad_alloc &) { return true; }

        return false;
    });
    REQUIRE(threw);

    CHECK(x.c_str() == ptr);
    CHECK(x.size() == size);
    CHECK(x.capacity() == capacity);
    CHECK(x == string::replicate(size, 'x'));
}

TEST_CASE("Failed resizing of a heap-allocated string is strongly exception safe") {
    constexpr auto size = 24u;

    auto x = string::replicate(size, 'x');
    auto *ptr = x.c_str();
    auto capacity = x.capacity();
    REQUIRE(string::is_on_heap(x));

    // NOTE: We need to ensure only one allocation occurs within `alloc::with_failure`
    //       This means extracting out any temporaries we need, and performing assertions outside of the lambda
    auto literal = string::replicate(1u, 'y');
    auto threw = alloc::with_failure([&] {
        try {
            x += literal;
        } catch (const std::bad_alloc &) { return true; }

        return false;
    });
    REQUIRE(threw);

    CHECK(x.c_str() == ptr);
    CHECK(x.size() == size);
    CHECK(x.capacity() == capacity);
    CHECK(x == string::replicate(size, 'x'));
}

// NOLINTEND(clang-analyzer-unix.Malloc)
