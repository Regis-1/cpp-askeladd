#include "State.h"
#include <lua.hpp>

namespace askl {

State::State(bool openLibs) {
  L_ = luaL_newstate();

  if (openLibs && L_)
    luaL_openlibs(L_);
}

State::~State() {
  lua_close(L_);
}

}
