#pragma once

#include "LuaTypes.hpp"

struct lua_State;

namespace askl {

class State {
public:
  State(bool openLibs = true);
  ~State();

  bool executeString(const std::string &script);

  LuaValue getValue(int index);
  LuaValue popValue();

  double popNumber();
  std::string popString();

private:
  lua_State *L_;
};

}
