#include <lua.hpp>
#include "State.h"
#include <iostream>

namespace askl {

namespace {
ExecuteResultType mapLoadError(const int &errCode) {
  switch(errCode) {
  case LUA_ERRSYNTAX: return ExecuteResultType::CompileError;
  case LUA_ERRMEM:    return ExecuteResultType::MemoryError;
  case LUA_ERRFILE:   return ExecuteResultType::IOError;
  default:            return ExecuteResultType::RuntimeError;
  }
}

ExecuteResultType mapRuntimeError(const int &errCode) {
  switch(errCode) {
  case LUA_ERRSYNTAX: return ExecuteResultType::CompileError;
  case LUA_ERRMEM:    return ExecuteResultType::MemoryError;
  case LUA_ERRFILE:   return ExecuteResultType::IOError;
  default:            return ExecuteResultType::RuntimeError;
  }
}
}

State::State(bool openLibs) {
  L_ = luaL_newstate();

  if (openLibs && L_)
    luaL_openlibs(L_);
}

State::~State() {
  lua_close(L_);
}

ExecuteResult State::executeString(const std::string &script) {
  if (script.empty()) {
    return {ExecuteResultType::CompileError, "Given script string was empty."};
  }

  int result = luaL_loadstring(L_, script.c_str());

  if (result != LUA_OK) {
    return {mapLoadError(result), popLuaError()};
  }

  return executeLoadedChunk(0, LUA_MULTRET);
}

ExecuteResult State::executeFile(const std::string &filepath) {
  if (filepath.empty()) {
    return {ExecuteResultType::IOError, "Given filepath was empty."};
  }

  int result = luaL_loadfile(L_, filepath.c_str());

  if (result != LUA_OK) {
    return {mapLoadError(result), popLuaError()};
  }

  return executeLoadedChunk(0, LUA_MULTRET);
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

ExecuteResult State::executeLoadedChunk(const int inCount, const int outCount) {
  ExecuteResult result {ExecuteResultType::Success, ""};

  int rc = lua_pcall(L_, inCount, outCount, 0);

  if (rc != LUA_OK) {
    result.type = mapRuntimeError(rc);
    result.msg = popLuaError();
  }

  return result;
}

std::string State::popLuaError() {
  std::string msg = lua_tostring(L_, -1);
  lua_pop(L_, 1);
  return msg;
}

}
