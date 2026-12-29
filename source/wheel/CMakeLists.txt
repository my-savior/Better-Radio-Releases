cmake_minimum_required(VERSION 3.24)
project(private_row_review LANGUAGES C CXX)
enable_testing()
add_executable(row_fixture owner.c fixture.cpp)
set_target_properties(row_fixture PROPERTIES C_STANDARD 11 C_STANDARD_REQUIRED YES
  C_EXTENSIONS NO CXX_STANDARD 20 CXX_STANDARD_REQUIRED YES CXX_EXTENSIONS NO
  COMPILE_WARNING_AS_ERROR YES)
if(MSVC)
  target_compile_options(row_fixture PRIVATE /W4 /WX /utf-8
    $<$<COMPILE_LANGUAGE:CXX>:/permissive->)
else()
  target_compile_options(row_fixture PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()
add_test(NAME independent_private_row COMMAND row_fixture synthetic)
