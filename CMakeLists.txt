cmake_minimum_required(VERSION 3.28)

add_subdirectory(depend/pugixml-1.15)
add_subdirectory(depend/lua-5.4.8)

project(Presi)

add_executable(Presi
src/Main.cpp
src/Application.cpp
src/Utils.cpp
src/PresentationFile.cpp
src/SlideFile.cpp
src/SlideObject.cpp
src/Presentation.cpp
src/Slide.cpp
src/Config.cpp
src/SlideImage.cpp
src/SlideText.cpp
src/Enums.cpp
src/SlideVideo.cpp
src/LuaAPI.cpp
src/LuaScript.cpp
src/ScriptManager.cpp
src/SlideModel.cpp
src/Camera3DAdapter.cpp
)

set_property(TARGET Presi PROPERTY CXX_STANDARD 20)
add_compile_definitions(-DPX_3D)
add_compile_definitions(-DPX_VIDEO)

target_include_directories(Presi PUBLIC include/ "../pixl/core/include/" "../pixl/utility/include/" "depend/pugixml-1.15/src/" "depend/lua-5.4.8/src/")
target_link_directories(Presi PUBLIC "../pixl/build/debug/core/")
target_link_libraries(Presi PUBLIC pixl-core pugixml lua)