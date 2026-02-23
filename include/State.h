#pragma once

#include <string>

struct lua_State;

namespace askl {

class State {
public:
  State(bool openLibs = true);
  ~State();

private:
  lua_State *L_;
};

}
