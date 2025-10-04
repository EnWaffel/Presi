cmake_minimum_required(VERSION 3.28)

project(lua)

file(GLOB_RECURSE SRC_FILES "src/*.c")
add_library(lua STATIC ${SRC_FILES})