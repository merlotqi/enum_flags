cmake_minimum_required(VERSION 3.14)
project(enum_flags LANGUAGES CXX)

include(GNUInstallDirs)

add_library(enum_flags INTERFACE)
add_library(enum_flags::enum_flags ALIAS enum_flags)
target_include_directories(
  enum_flags INTERFACE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
                       $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)

option(ENUM_FLAGS_BUILD_TESTS "Build enum_flags tests" ON)
set(ENUM_FLAGS_TEST_CXX_STANDARD
    "17"
    CACHE STRING "C++ standard for enum_flags tests (e.g. 17 or 20)")

if(ENUM_FLAGS_BUILD_TESTS)
  enable_testing()
  foreach(_name IN ITEMS test_basic_enum test_namespace_enum test_class_enum test_nested_namespace)
    add_executable(${_name} ${_name}.cpp)
    target_link_libraries(${_name} PRIVATE enum_flags)
    set_target_properties(
      ${_name}
      PROPERTIES CXX_STANDARD ${ENUM_FLAGS_TEST_CXX_STANDARD}
                 CXX_STANDARD_REQUIRED ON
                 CXX_EXTENSIONS OFF)
    add_test(NAME ${_name} COMMAND ${_name})
  endforeach()
endif()

install(FILES enum_flags.hpp DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(
  TARGETS enum_flags
  EXPORT enum_flags_targets
  INCLUDES
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

install(
  EXPORT enum_flags_targets
  FILE enum_flagsTargets.cmake
  NAMESPACE enum_flags::
  DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/enum_flags)

file(
  WRITE ${CMAKE_CURRENT_BINARY_DIR}/enum_flagsConfig.cmake
  "include(\"\${CMAKE_CURRENT_LIST_DIR}/enum_flagsTargets.cmake\")\n")

install(FILES ${CMAKE_CURRENT_BINARY_DIR}/enum_flagsConfig.cmake
        DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/enum_flags)
