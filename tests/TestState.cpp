#include <catch2/catch_test_macros.hpp>
#include "State.h"

TEST_CASE("Execute string Lua script", "[state]") {
  using namespace askl;
  State state;

  SECTION("Executing valid Lua string return true & number") {
    ExecuteResult result = state.executeString("return 5 + 9, 7");
    REQUIRE(result.type == ExecuteResultType::Success);

    LuaValue second = state.getValue(-1);
    REQUIRE(getLuaType(second) == LuaType::number);
    REQUIRE(state.popNumber() == 7);

    LuaValue first = state.getValue(-1);
    REQUIRE(getLuaType(first) == LuaType::number);
    REQUIRE(state.popNumber() == 14);
  }

  SECTION("Executing valid Lua string return true & string") {
    ExecuteResult result = state.executeString(R"(return "hello world")");
    REQUIRE(result.type == ExecuteResultType::Success);

    LuaValue top = state.getValue(-1);
    REQUIRE(getLuaType(top) == LuaType::string);
    REQUIRE(state.popString() == "hello world");
  }

  SECTION("Executing invalid Lua string returns false") {
    ExecuteResult result = state.executeString("retr 3+");
    REQUIRE(result.type == ExecuteResultType::CompileError);
  }
}

TEST_CASE("Execute file Lua script", "[state]") {
  using namespace askl;
  State state;
  std::string scriptsDir = TEST_SCRIPT_DIR;

  SECTION("Executing valid Lua file returns Success & number on stack") {
    ExecuteResult result = state.executeFile(scriptsDir + "validScript.lua");
    REQUIRE(result.type == ExecuteResultType::Success);

    LuaValue second = state.getValue(-1);
    REQUIRE(getLuaType(second) == LuaType::number);
    REQUIRE(state.popNumber() == 13);

    LuaValue first = state.getValue(-1);
    REQUIRE(getLuaType(first) == LuaType::string);
    REQUIRE(state.popString() == "valid");
  }

  SECTION("Executing invalid Lua file returns CompileError") {
    ExecuteResult result = state.executeFile(scriptsDir + "invalidScript.lua");
    REQUIRE(result.type == ExecuteResultType::CompileError);
  }

  SECTION("Executing missing Lua file returns IOError") {
    ExecuteResult result = state.executeFile(scriptsDir + "missing.lua");
    REQUIRE(result.type == ExecuteResultType::IOError);
  }
}
