#pragma once

#include <type_traits>
#include <utility>

#if defined(__has_include)
#if __has_include(<version>)
#include <version>
#endif
#endif

#if defined(__cpp_lib_bitops) && __cpp_lib_bitops >= 201902L
#include <bit>
#define ENUM_FLAGS_HAS_BIT 1
#endif

#if defined(__cpp_concepts) && __cpp_concepts >= 201907L
#define ENUM_FLAGS_HAS_CONCEPTS 1
#endif

namespace enum_flags {

struct enable_flag_ops {};

// Opt-in switch: users must provide `enable_flag_ops flag_enable(MyEnum)`
// in an associated namespace. The deleted primary template makes the
// SFINAE probe below fail when no such overload exists.
template <typename E>
enable_flag_ops flag_enable(E) = delete;

namespace detail {

template <typename E, typename = void>
struct is_enabled_impl : std::false_type {};

template <typename E>
struct is_enabled_impl<E, std::void_t<decltype(flag_enable(std::declval<E>()))>> : std::true_type {};

}  // namespace detail

template <typename E>
inline constexpr bool is_enabled_v = std::is_enum_v<E> && detail::is_enabled_impl<E>::value;

#ifdef ENUM_FLAGS_HAS_CONCEPTS
template <typename E>
concept FlagEnum = is_enabled_v<E>;
#endif

template <typename E>
constexpr auto to_underlying(E e) noexcept {
  static_assert(std::is_enum_v<E>, "enum_flags: E must be an enum type");
  return static_cast<std::underlying_type_t<E>>(e);
}

template <typename E>
struct flag_check {
  static constexpr void assert_valid() {
    static_assert(std::is_enum_v<E>, "enum_flags: E must be an enum type");
    static_assert(is_enabled_v<E>,
                  "enum_flags: Enum type E has not enabled flag operations.\n"
                  "To enable, add: enum_flags::enable_flag_ops flag_enable(MyEnum);");
  }
};

template <typename E>
constexpr E set_flag(E value, E flag, bool on = true) noexcept {
  flag_check<E>::assert_valid();
  auto v = to_underlying(value);
  auto f = to_underlying(flag);
  return static_cast<E>(on ? (v | f) : (v & ~f));
}

template <typename E>
constexpr E clear_flag(E value, E flag) noexcept {
  flag_check<E>::assert_valid();
  return static_cast<E>(to_underlying(value) & ~to_underlying(flag));
}

template <typename E>
constexpr E toggle_flag(E value, E flag) noexcept {
  flag_check<E>::assert_valid();
  return static_cast<E>(to_underlying(value) ^ to_underlying(flag));
}

template <typename E>
constexpr bool any(E value) noexcept {
  flag_check<E>::assert_valid();
  return to_underlying(value) != 0;
}

template <typename E>
constexpr bool none(E value) noexcept {
  flag_check<E>::assert_valid();
  return to_underlying(value) == 0;
}

template <typename E>
constexpr bool test(E value, E mask) noexcept {
  flag_check<E>::assert_valid();
  return (to_underlying(value) & to_underlying(mask)) != 0;
}

template <typename E>
constexpr bool all(E value, E mask) noexcept {
  flag_check<E>::assert_valid();
  return (to_underlying(value) & to_underlying(mask)) == to_underlying(mask);
}

template <typename E>
constexpr int count(E value) noexcept {
  flag_check<E>::assert_valid();
  using U = std::make_unsigned_t<std::underlying_type_t<E>>;
  auto v = static_cast<U>(to_underlying(value));
#ifdef ENUM_FLAGS_HAS_BIT
  return static_cast<int>(std::popcount(v));
#else
  int n = 0;
  while (v) {
    v &= static_cast<U>(v - 1);
    ++n;
  }
  return n;
#endif
}

template <typename E>
constexpr E& set_assign(E& value, E flag, bool on = true) noexcept {
  flag_check<E>::assert_valid();
  return value = set_flag(value, flag, on);
}

template <typename E>
constexpr E& clear_assign(E& value, E flag) noexcept {
  return set_assign(value, flag, false);
}

template <typename E>
constexpr E& toggle_assign(E& value, E flag) noexcept {
  flag_check<E>::assert_valid();
  value = static_cast<E>(to_underlying(value) ^ to_underlying(flag));
  return value;
}

#ifdef ENUM_FLAGS_HAS_CONCEPTS
#define ENUM_FLAGS_CONSTRAINT(E) enum_flags::FlagEnum E
#else
#define ENUM_FLAGS_CONSTRAINT(E) typename E, typename = std::enable_if_t<enum_flags::is_enabled_v<E>>
#endif

template <ENUM_FLAGS_CONSTRAINT(E)>
constexpr E operator|(E lhs, E rhs) noexcept {
  return static_cast<E>(enum_flags::to_underlying(lhs) | enum_flags::to_underlying(rhs));
}

template <ENUM_FLAGS_CONSTRAINT(E)>
constexpr E operator&(E lhs, E rhs) noexcept {
  return static_cast<E>(enum_flags::to_underlying(lhs) & enum_flags::to_underlying(rhs));
}

template <ENUM_FLAGS_CONSTRAINT(E)>
constexpr E operator^(E lhs, E rhs) noexcept {
  return static_cast<E>(enum_flags::to_underlying(lhs) ^ enum_flags::to_underlying(rhs));
}

template <ENUM_FLAGS_CONSTRAINT(E)>
constexpr E operator~(E e) noexcept {
  return static_cast<E>(~enum_flags::to_underlying(e));
}

template <ENUM_FLAGS_CONSTRAINT(E)>
constexpr E& operator|=(E& lhs, E rhs) noexcept {
  return lhs = (lhs | rhs);
}

template <ENUM_FLAGS_CONSTRAINT(E)>
constexpr E& operator&=(E& lhs, E rhs) noexcept {
  return lhs = (lhs & rhs);
}

template <ENUM_FLAGS_CONSTRAINT(E)>
constexpr E& operator^=(E& lhs, E rhs) noexcept {
  return lhs = (lhs ^ rhs);
}

#undef ENUM_FLAGS_CONSTRAINT

}  // namespace enum_flags

using enum_flags::operator|;
using enum_flags::operator&;
using enum_flags::operator^;
using enum_flags::operator~;
using enum_flags::operator|=;
using enum_flags::operator&=;
using enum_flags::operator^=;

#undef ENUM_FLAGS_HAS_BIT
#undef ENUM_FLAGS_HAS_CONCEPTS