@echo off

mkdir wslG++TestBuild

pushd wslG++TestBuild
    wsl g++ -std=c++20 -Wall -Wextra -Wpedantic ^
    -fsanitize=address,undefined ^
    -g ../tests/test.cpp -o test
popd

wsl ./wslG++TestBuild/test

pause