cmake_minimum_required(VERSION 3.28)

project(askeladd VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# LuaJIT External Project
include(ExternalProject)

set(LUAJIT_PREFIX ${PROJECT_BINARY_DIR}/third_party/luajit)
set(LUAJIT_INCLUDE_DIR ${LUAJIT_PREFIX}/include/luajit-2.1)
set(LUAJIT_LIB_PATH ${LUAJIT_PREFIX}/lib/libluajit-5.1.a)

file(MAKE_DIRECTORY ${LUAJIT_INCLUDE_DIR})

ExternalProject_Add(luajit_proj
    SOURCE_DIR ${PROJECT_SOURCE_DIR}/third_party/luajit
    PREFIX ${LUAJIT_PREFIX}
    INSTALL_DIR ${LUAJIT_PREFIX}

    CONFIGURE_COMMAND ""
    BUILD_COMMAND make
    INSTALL_COMMAND make install PREFIX=<INSTALL_DIR>

    BUILD_IN_SOURCE ON
    BUILD_BYPRODUCTS ${LUAJIT_LIB_PATH}
)

# Imported Target
add_library(luajit STATIC IMPORTED GLOBAL)
set_target_properties(luajit PROPERTIES
    IMPORTED_LOCATION ${LUAJIT_LIB_PATH}
    INTERFACE_INCLUDE_DIRECTORIES ${LUAJIT_INCLUDE_DIR}
)
add_dependencies(luajit luajit_proj)

# Main Library
add_library(askeladd STATIC src/State.cpp)

target_include_directories(askeladd PUBLIC include)

target_link_libraries(askeladd PRIVATE luajit)

# Testing
include(CTest)
if(BUILD_TESTING)
  add_subdirectory(tests)
endif()
