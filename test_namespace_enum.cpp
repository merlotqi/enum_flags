#include <cassert>
#include <iostream>

#include "enum_flags.hpp"

// Test 2: Enum inside a namespace
namespace MyNamespace {
enum NamespaceFlags {
  None = 0,
  Read = 1 << 0,
  Write = 1 << 1,
  Execute = 1 << 2
};

// Enable flag operations for NamespaceFlags.
// The opt-in must live in the enum's associated namespace so ADL can find it.
enum_flags::enable_flag_ops flag_enable(NamespaceFlags);
}  // namespace MyNamespace

void test_namespace_enum() {
  std::cout << "Testing namespace enum..." << std::endl;

  using MyNamespace::NamespaceFlags;

  // Test bitwise operations
  auto perms = NamespaceFlags::Read | NamespaceFlags::Write;
  assert(enum_flags::test(perms, NamespaceFlags::Read));
  assert(enum_flags::test(perms, NamespaceFlags::Write));
  assert(!enum_flags::test(perms, NamespaceFlags::Execute));

  // Test flag manipulation
  perms = enum_flags::set_flag(perms, NamespaceFlags::Execute);
  assert(enum_flags::test(perms, NamespaceFlags::Execute));

  perms = enum_flags::clear_flag(perms, NamespaceFlags::Read);
  assert(!enum_flags::test(perms, NamespaceFlags::Read));
  assert(enum_flags::test(perms, NamespaceFlags::Write));
  assert(enum_flags::test(perms, NamespaceFlags::Execute));

  // Test assignment operations
  enum_flags::set_assign(perms, NamespaceFlags::Read, true);
  assert(enum_flags::test(perms, NamespaceFlags::Read));

  enum_flags::toggle_assign(perms, NamespaceFlags::Write);
  assert(!enum_flags::test(perms, NamespaceFlags::Write));

  // Test query operations
  assert(enum_flags::any(perms));
  assert(!enum_flags::none(perms));
  assert(enum_flags::all(perms, NamespaceFlags::Read | NamespaceFlags::Execute));
  assert(!enum_flags::all(perms, NamespaceFlags::Read | NamespaceFlags::Write));
  assert(enum_flags::count(perms) == 2);

  std::cout << "Namespace enum tests passed!" << std::endl;
}

int main() {
  test_namespace_enum();
  return 0;
}
