# Installing enum_flags

This project is a **single-header** library. There is nothing to compile for normal use.

## Get the sources

Clone the repository or unpack a release archive so that `enum_flags.hpp` is on disk.

## Install the header

**Manual:** Copy `enum_flags.hpp` into your project (or system include tree) and add that directory to your compiler include path.

**CMake install:** From a build directory after configuring this project:

```sh
cmake --install build --prefix /path/to/install
```

This installs:

- `include/enum_flags.hpp`
- A CMake package under `lib/cmake/enum_flags/` (`find_package(enum_flags CONFIG)` and target `enum_flags::enum_flags`)

The install prefix defaults to platform-specific locations if `--prefix` is omitted.

## Verify

See [README.md](README.md) **Building and testing** for how to build and run the bundled tests with CMake and `ctest`.
