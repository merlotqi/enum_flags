#include <cassert>
#include <iostream>

#include "enum_flags.hpp"

// Test: Enum inside nested namespaces (the problematic case)
namespace Outer {
namespace Inner {
enum NestedFlags {
  None = 0,
  Flag1 = 1 << 0,
  Flag2 = 1 << 1,
  Flag3 = 1 << 2
};

// Enable flag operations for NestedFlags.
// The opt-in must live in the enum's associated namespace so ADL can find it.
enum_flags::enable_flag_ops flag_enable(NestedFlags);
}  // namespace Inner
}  // namespace Outer

// Another namespace to test cross-namespace usage
namespace AnotherNamespace {
void test_cross_namespace() {
  using Outer::Inner::NestedFlags;

  // These should work now with the fix
  auto flags = NestedFlags::Flag1 | NestedFlags::Flag2;
  assert(enum_flags::test(flags, NestedFlags::Flag1));
  assert(enum_flags::test(flags, NestedFlags::Flag2));

  // Bitwise AND
  auto masked = flags & NestedFlags::Flag1;
  assert(enum_flags::test(masked, NestedFlags::Flag1));
  assert(!enum_flags::test(masked, NestedFlags::Flag2));

  // Bitwise OR assignment
  flags |= NestedFlags::Flag3;
  assert(enum_flags::test(flags, NestedFlags::Flag3));

  // Bitwise NOT
  auto inverted = ~NestedFlags::Flag1;
  assert(!enum_flags::test(inverted, NestedFlags::Flag1));

  std::cout << "Cross-namespace test passed!" << std::endl;
}
}  // namespace AnotherNamespace

void test_nested_namespace() {
  std::cout << "Testing nested namespace enum..." << std::endl;

  using Outer::Inner::NestedFlags;

  // Test bitwise operations - these should work with ADL
  auto flags = NestedFlags::Flag1 | NestedFlags::Flag2;
  assert(enum_flags::test(flags, NestedFlags::Flag1));
  assert(enum_flags::test(flags, NestedFlags::Flag2));
  assert(!enum_flags::test(flags, NestedFlags::Flag3));

  // Test bitwise AND
  auto masked = flags & NestedFlags::Flag1;
  assert(enum_flags::test(masked, NestedFlags::Flag1));
  assert(!enum_flags::test(masked, NestedFlags::Flag2));

  // Test bitwise XOR
  auto xored = flags ^ NestedFlags::Flag1;
  assert(!enum_flags::test(xored, NestedFlags::Flag1));
  assert(enum_flags::test(xored, NestedFlags::Flag2));

  // Test bitwise NOT
  auto inverted = ~NestedFlags::Flag1;
  assert(!enum_flags::test(inverted, NestedFlags::Flag1));

  // Test compound assignments
  flags |= NestedFlags::Flag3;
  assert(enum_flags::test(flags, NestedFlags::Flag3));

  flags &= NestedFlags::Flag1;
  assert(enum_flags::test(flags, NestedFlags::Flag1));
  assert(!enum_flags::test(flags, NestedFlags::Flag2));

  flags ^= NestedFlags::Flag1;
  assert(!enum_flags::test(flags, NestedFlags::Flag1));

  std::cout << "Nested namespace enum tests passed!" << std::endl;
}

int main() {
  test_nested_namespace();
  AnotherNamespace::test_cross_namespace();
  return 0;
}