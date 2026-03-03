include(FetchContent)

FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG v3.13.0)

FetchContent_MakeAvailable(Catch2)

add_executable(main_tests
  TestState.cpp)

target_link_libraries(main_tests
  PRIVATE
  askeladd
  Catch2::Catch2WithMain)

target_compile_definitions(main_tests
  PRIVATE TEST_SCRIPT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/scripts/")

include(Catch)
catch_discover_tests(main_tests)
