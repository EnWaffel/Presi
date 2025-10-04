@echo off
cd build
cmake -DCMAKE_BUILD_TYPE=Debug -G "MinGW Makefiles" ../
mingw32-make -j8
cd ..
copy /y /v build\Presi.exe Presi.exe