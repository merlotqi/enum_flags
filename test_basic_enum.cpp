#include <cassert>
#include <iostream>

#include "enum_flags.hpp"

// Test 1: Basic enum without any namespace or class
enum BasicFlags {
  None = 0,
  Flag1 = 1 << 0,
  Flag2 = 1 << 1,
  Flag3 = 1 << 2
};

// Enable flag operations for BasicFlags
enum_flags::enable_flag_ops flag_enable(BasicFlags);

void test_basic_enum() {
  std::cout << "Testing basic enum..." << std::endl;

  // Test bitwise operations
  auto flags = BasicFlags::Flag1 | BasicFlags::Flag2;
  assert(enum_flags::test(flags, BasicFlags::Flag1));
  assert(enum_flags::test(flags, BasicFlags::Flag2));
  assert(!enum_flags::test(flags, BasicFlags::Flag3));

  // Test flag manipulation
  flags = enum_flags::set_flag(flags, BasicFlags::Flag3);
  assert(enum_flags::test(flags, BasicFlags::Flag3));

  flags = enum_flags::clear_flag(flags, BasicFlags::Flag1);
  assert(!enum_flags::test(flags, BasicFlags::Flag1));
  assert(enum_flags::test(flags, BasicFlags::Flag2));
  assert(enum_flags::test(flags, BasicFlags::Flag3));

  // Test assignment operations
  enum_flags::set_assign(flags, BasicFlags::Flag1, true);
  assert(enum_flags::test(flags, BasicFlags::Flag1));

  enum_flags::clear_assign(flags, BasicFlags::Flag2);
  assert(!enum_flags::test(flags, BasicFlags::Flag2));

  // Test query operations
  assert(enum_flags::any(flags));
  assert(!enum_flags::none(flags));
  assert(enum_flags::all(flags, BasicFlags::Flag1 | BasicFlags::Flag3));
  assert(!enum_flags::all(flags, BasicFlags::Flag1 | BasicFlags::Flag2));
  assert(enum_flags::count(flags) == 2);

  std::cout << "Basic enum tests passed!" << std::endl;
}

int main() {
  test_basic_enum();
  return 0;
}
