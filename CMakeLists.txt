cmake_minimum_required(VERSION 3.20)
project(Storevia VERSION 0.1.0 LANGUAGES C)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

option(STOREVIA_BUILD_TESTS "Build Storevia test suites" OFF)
option(STOREVIA_BUILD_EXAMPLES "Build Storevia examples" OFF)
option(STOREVIA_STRICT_WARNINGS "Enable strict warnings on Storevia targets" ON)
option(STOREVIA_BUILD_ARCHIVED_MODULE_TESTS "Run preserved module test programs" OFF)
option(STOREVIA_BUILD_MODULE_SOURCE_CHECKS "Compile preserved module implementations" OFF)

set(STOREVIA_SOURCES
    src/dma_chunk_count_u32.c
    src/dma_descriptor_span_u32.c
    src/dma_last_chunk_u32.c
    src/eeprom_max_wear_slot_u32.c
    src/eeprom_min_wear_slot_u32.c
    src/opt_stagnation_count_u32.c
    src/opt_budget_remaining_u32.c
    src/pool_block_index_u32.c)

add_library(storevia STATIC ${STOREVIA_SOURCES})
add_library(Storevia::Storevia ALIAS storevia)
set_target_properties(storevia PROPERTIES
    EXPORT_NAME Storevia
    C_STANDARD 99
    C_STANDARD_REQUIRED YES
    C_EXTENSIONS NO)
target_compile_features(storevia PUBLIC c_std_99)
target_include_directories(storevia PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>)
if(STOREVIA_STRICT_WARNINGS)
  if(MSVC)
    target_compile_options(storevia PRIVATE /W4 /WX)
  else()
    target_compile_options(storevia PRIVATE -Wall -Wextra -Wpedantic -Werror)
  endif()
endif()

install(TARGETS storevia EXPORT StoreviaTargets
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
install(DIRECTORY include/storevia/ DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}/storevia)
install(EXPORT StoreviaTargets FILE StoreviaTargets.cmake NAMESPACE Storevia::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Storevia)
configure_package_config_file(cmake/StoreviaConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/StoreviaConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Storevia)
write_basic_package_version_file(${CMAKE_CURRENT_BINARY_DIR}/StoreviaConfigVersion.cmake
    VERSION ${PROJECT_VERSION} COMPATIBILITY SameMajorVersion)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/StoreviaConfig.cmake
              ${CMAKE_CURRENT_BINARY_DIR}/StoreviaConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/Storevia)

if(STOREVIA_BUILD_TESTS)
  enable_testing()
  file(GLOB STOREVIA_PUBLIC_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/storevia/*.h")
  foreach(public_header IN LISTS STOREVIA_PUBLIC_HEADERS)
    get_filename_component(header_name "${public_header}" NAME)
    get_filename_component(header_stem "${public_header}" NAME_WE)
    file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${header_stem}.c"
        "#include <storevia/${header_name}>\nint main(void) { return 0; }\n")
    add_executable("storevia_header_${header_stem}" "${CMAKE_CURRENT_BINARY_DIR}/generated/header_${header_stem}.c")
    target_link_libraries("storevia_header_${header_stem}" PRIVATE Storevia::Storevia)
    target_compile_features("storevia_header_${header_stem}" PRIVATE c_std_99)
    if(STOREVIA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options("storevia_header_${header_stem}" PRIVATE /W4 /WX)
      else()
        target_compile_options("storevia_header_${header_stem}" PRIVATE -Wall -Wextra -Wpedantic -Werror)
      endif()
    endif()
    add_test(NAME "Storevia_header_${header_stem}" COMMAND "storevia_header_${header_stem}")
  endforeach()

  include(CheckLanguage)
  check_language(CXX)
  if(CMAKE_CXX_COMPILER)
    enable_language(CXX)
    file(GLOB STOREVIA_CXX_HEADERS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/include/storevia/*.h")
    file(WRITE "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "")
    foreach(public_header IN LISTS STOREVIA_CXX_HEADERS)
      get_filename_component(header_name "${public_header}" NAME)
      file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "#include <storevia/${header_name}>\n")
    endforeach()
    file(APPEND "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp" "int main() { return 0; }\n")
    add_executable(storevia_cpp_headers "${CMAKE_CURRENT_BINARY_DIR}/generated/all_headers.cpp")
    target_link_libraries(storevia_cpp_headers PRIVATE Storevia::Storevia)
    set_target_properties(storevia_cpp_headers PROPERTIES CXX_STANDARD 98 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO)
    add_test(NAME Storevia_cpp_public_headers COMMAND storevia_cpp_headers)
  endif()

  file(GLOB STOREVIA_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/*.c")
  foreach(test_source IN LISTS STOREVIA_TESTS)
    get_filename_component(test_stem "${test_source}" NAME_WE)
    add_executable("storevia_test_${test_stem}" "${test_source}")
    target_link_libraries("storevia_test_${test_stem}" PRIVATE Storevia::Storevia)
    target_compile_features("storevia_test_${test_stem}" PRIVATE c_std_99)
    if(STOREVIA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options("storevia_test_${test_stem}" PRIVATE /W4 /WX /UNDEBUG)
      else()
        target_compile_options("storevia_test_${test_stem}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
      endif()
    endif()
    add_test(NAME "Storevia_unit_${test_stem}" COMMAND "storevia_test_${test_stem}")
  endforeach()

  if(STOREVIA_BUILD_ARCHIVED_MODULE_TESTS)
    file(GLOB_RECURSE STOREVIA_MODULE_TESTS CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/tests/*.c")
    foreach(test_source IN LISTS STOREVIA_MODULE_TESTS)
      get_filename_component(test_dir "${test_source}" DIRECTORY)
      get_filename_component(module_dir "${test_dir}" DIRECTORY)
      file(GLOB module_sources "${module_dir}/src/*.c")
      if(NOT module_sources)
        continue()
      endif()
      file(READ "${test_source}" test_contents)
      file(RELATIVE_PATH relative_test "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules" "${test_source}")
      string(REGEX REPLACE "[^A-Za-z0-9_]" "_" test_stem "${relative_test}")
      string(SHA1 test_hash "${relative_test}")
      string(SUBSTRING "${test_hash}" 0 12 test_hash)
      set(snapshot_dir "${CMAKE_CURRENT_BINARY_DIR}/oracle_snapshots/${test_hash}")
      file(MAKE_DIRECTORY "${snapshot_dir}")
      string(PREPEND test_contents "#include <stddef.h>\n")
      string(REGEX REPLACE "(#include[ \t]*[<\"])([^>\"\n]*/)*pc_([A-Za-z0-9_]+)\\.h[>\"]" "#include <storevia/\\3.h>" test_contents "${test_contents}")
      string(REPLACE "pc_" "storevia_" test_contents "${test_contents}")
      file(WRITE "${snapshot_dir}/test.c" "${test_contents}")
      set(oracle_target "storevia_oracle_${test_hash}")
      add_executable("${oracle_target}" "${snapshot_dir}/test.c")
      target_link_libraries("${oracle_target}" PRIVATE Storevia::Storevia)
      target_include_directories("${oracle_target}" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
      target_compile_features("${oracle_target}" PRIVATE c_std_99)
      if(STOREVIA_STRICT_WARNINGS)
        if(MSVC)
          target_compile_options("${oracle_target}" PRIVATE /W4 /WX /UNDEBUG)
        else()
          target_compile_options("${oracle_target}" PRIVATE -Wall -Wextra -Wpedantic -Werror -UNDEBUG)
        endif()
      endif()
      add_test(NAME "Storevia_oracle_${test_stem}" COMMAND "${oracle_target}")
    endforeach()
  endif()
endif()

if(STOREVIA_BUILD_MODULE_SOURCE_CHECKS)
  file(GLOB_RECURSE STOREVIA_MODULE_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/tests/oracle/legacy_modules/*/src/*.c")
  if(STOREVIA_MODULE_SOURCES)
    add_library(storevia_module_sources OBJECT EXCLUDE_FROM_ALL ${STOREVIA_MODULE_SOURCES})
    target_include_directories(storevia_module_sources PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}/include"
        "${CMAKE_CURRENT_SOURCE_DIR}/tests/legacy_compat")
    target_compile_features(storevia_module_sources PRIVATE c_std_99)
    if(STOREVIA_STRICT_WARNINGS)
      if(MSVC)
        target_compile_options(storevia_module_sources PRIVATE /W4 /WX)
      else()
        target_compile_options(storevia_module_sources PRIVATE -Wall -Wextra -Wpedantic -Werror)
      endif()
    endif()
  endif()
endif()

if(STOREVIA_BUILD_EXAMPLES)
  add_executable(storevia_dma_chunking_example examples/dma_chunking.c)
  target_link_libraries(storevia_dma_chunking_example PRIVATE Storevia::Storevia)
  target_compile_features(storevia_dma_chunking_example PRIVATE c_std_99)
  if(STOREVIA_STRICT_WARNINGS)
    if(MSVC)
      target_compile_options(storevia_dma_chunking_example PRIVATE /W4 /WX)
    else()
      target_compile_options(storevia_dma_chunking_example PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()
  endif()
endif()
