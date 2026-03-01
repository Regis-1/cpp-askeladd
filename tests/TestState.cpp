#include <catch2/catch_test_macros.hpp>
#include "State.h"

TEST_CASE("Execute string Lua script", "[state]") {
  using namespace askl;
  State state;

  SECTION("Executing valid Lua string return true & number") {
    bool result = state.executeString("return 5 + 9");
    REQUIRE(result);

    LuaValue top = state.getValue(-1);
    REQUIRE(getLuaType(top) == LuaType::number);
    REQUIRE(state.popNumber() == 14);
  }

  SECTION("Executing valid Lua string return true & string") {
    bool result = state.executeString(R"(return "hello world")");
    REQUIRE(result);

    LuaValue top = state.getValue(-1);
    REQUIRE(getLuaType(top) == LuaType::string);
    REQUIRE(state.popString() == "hello world");
  }

  SECTION("Executing invalid Lua string returns false") {
    bool result = state.executeString("retr 3+");
    REQUIRE_FALSE(result);
    state.popString();
  }
}
