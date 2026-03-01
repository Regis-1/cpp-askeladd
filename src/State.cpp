#include <lua.hpp>
#include "State.h"

namespace askl {

State::State(bool openLibs) {
  L_ = luaL_newstate();

  if (openLibs && L_)
    luaL_openlibs(L_);
}

State::~State() {
  lua_close(L_);
}

bool State::executeString(const std::string &script) {
  if (luaL_dostring(L_, script.c_str()) != LUA_OK) {
    return false;
  }

  return true;
}

LuaValue State::getValue(int index) {
  switch (lua_type(L_, index)) {

  case LUA_TNIL:
    return LuaNil::make();

  case LUA_TBOOLEAN:
    return LuaBoolean::make(lua_toboolean(L_, index) == 1);

  case LUA_TNUMBER:
    return LuaNumber::make(
      static_cast<double>(lua_tonumber(L_, index)));

  case LUA_TSTRING:
    return LuaString::make(lua_tostring(L_, index));
  }

  return LuaNil::make();
}

LuaValue State::popValue() {
  LuaValue value = getValue(-1);
  lua_pop(L_, 1);

  return value;
}

double State::popNumber() {
  LuaNumber result = std::get<LuaNumber>(popValue());
  return result.value;
}

std::string State::popString() {
  LuaString result = std::get<LuaString>(popValue());
  return result.value;
}

}
