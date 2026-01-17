# Enum Flags

A modern C++ library for type-safe flag operations on enum types.

## Features

- **Type-safe flag operations**: Perform bitwise operations on enum types without losing type safety
- **Modern C++ support**: Leverages C++20 concepts and features when available
- **Minimal overhead**: Zero-cost abstractions with compile-time optimizations
- **Comprehensive API**: Complete set of flag manipulation functions and operators

## Quick Start

### Enable Flag Operations

To enable flag operations for an enum type, add a declaration:

```cpp
enum class MyFlags {
    None = 0,
    Flag1 = 1 << 0,
    Flag2 = 1 << 1,
    Flag3 = 1 << 2
};

// Enable flag operations for MyFlags
enum_flags::enable_flag_ops flag_enable(MyFlags);
```

### Basic Usage

```cpp
#include "enum_flags.hpp"

enum class Permissions {
    None = 0,
    Read = 1 << 0,
    Write = 1 << 1,
    Execute = 1 << 2
};

enum_flags::enable_flag_ops flag_enable(Permissions);

int main() {
    // Combine flags using bitwise OR
    auto perms = Permissions::Read | Permissions::Write;
    
    // Test if a flag is set
    bool has_read = enum_flags::test(perms, Permissions::Read);
    
    // Set a flag
    perms = enum_flags::set_flag(perms, Permissions::Execute);
    
    // Clear a flag
    perms = enum_flags::clear_flag(perms, Permissions::Write);
    
    // Toggle a flag
    perms = enum_flags::toggle_flag(perms, Permissions::Read);
    
    return 0;
}
```

## API Reference

### Flag Operations

- `set_flag(value, flag, on = true)` - Set or clear a flag
- `clear_flag(value, flag)` - Clear a flag
- `toggle_flag(value, flag)` - Toggle a flag
- `set_assign(value, flag, on = true)` - Assignment version of set_flag
- `clear_assign(value, flag)` - Assignment version of clear_flag
- `toggle_assign(value, flag)` - Assignment version of toggle_flag

### Query Operations

- `any(value)` - Check if any flags are set
- `none(value)` - Check if no flags are set
- `test(value, mask)` - Check if any flags in mask are set
- `all(value, mask)` - Check if all flags in mask are set
- `count(value)` - Count the number of set flags

### Bitwise Operators

When flag operations are enabled for an enum type, the following operators are automatically available:

- `operator|` - Bitwise OR (combine flags)
- `operator&` - Bitwise AND (intersection)
- `operator^` - Bitwise XOR (difference)
- `operator~` - Bitwise NOT (complement)
- `operator|=` - Compound OR assignment
- `operator&=` - Compound AND assignment
- `operator^=` - Compound XOR assignment

## Requirements

- C++17 or later
- Optional C++20 support for enhanced features:
  - Concepts for better type checking
  - `std::popcount` for optimized flag counting

## Installation

Simply copy `enum_flags.hpp` to your project and include it:

```cpp
#include "enum_flags.hpp"
```

## Design Philosophy

This library follows several key principles:

1. **Type Safety**: All operations maintain enum type safety and prevent accidental mixing of different enum types
2. **Zero Cost**: Operations are optimized away at compile time when possible
3. **Explicit Opt-in**: Flag operations must be explicitly enabled for each enum type
4. **Modern C++**: Takes advantage of modern C++ features while maintaining backward compatibility

## Examples

### File Permissions

```cpp
enum class FileMode {
    None = 0,
    Read = 1 << 0,
    Write = 1 << 1,
    Execute = 1 << 2,
    Append = 1 << 3
};

enum_flags::enable_flag_ops flag_enable(FileMode);

void set_file_mode(FileMode& mode, FileMode flags) {
    mode |= flags;
}

bool has_permission(FileMode mode, FileMode permission) {
    return enum_flags::test(mode, permission);
}
```

### UI State Flags

```cpp
enum class WidgetState {
    None = 0,
    Enabled = 1 << 0,
    Visible = 1 << 1,
    Focused = 1 << 2,
    Hovered = 1 << 3
};

enum_flags::enable_flag_ops flag_enable(WidgetState);

class Widget {
    WidgetState state_ = WidgetState::None;
    
public:
    void set_enabled(bool enabled) {
        enum_flags::set_assign(state_, WidgetState::Enabled, enabled);
    }
    
    bool is_enabled() const {
        return enum_flags::test(state_, WidgetState::Enabled);
    }
    
    void set_visible(bool visible) {
        enum_flags::set_assign(state_, WidgetState::Visible, visible);
    }
    
    bool is_visible() const {
        return enum_flags::test(state_, WidgetState::Visible);
    }
};
```

## License

This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.
