@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvarsall.bat" x64 > nul
mkdir testBuild
pushd testBuild
    cl ^
        ../tests/test.cpp ^
    /std:c++20 /fsanitize=address /W4 /WX- /Zi /EHsc /DEBUG
popd

testBuild\test.exe