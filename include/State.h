#pragma once

#include "LuaTypes.hpp"

struct lua_State;

namespace askl {

enum class ExecuteResultType {
  Success,
  ErrorError,
  MemoryError,
  IOError,
  CompileError,
  RuntimeError
};

struct ExecuteResult {
  ExecuteResultType type;
  std::string msg;
};

class State {
public:
  State(bool openLibs = true);
  ~State();

  ExecuteResult executeString(const std::string &script);
  ExecuteResult executeFile(const std::string &filepath);

  LuaValue getValue(int index);
  LuaValue popValue();

  double popNumber();
  std::string popString();

private:
  ExecuteResult executeLoadedChunk(const int inCount, const int outCount);
  std::string popLuaError();

  lua_State *L_;
};

}
