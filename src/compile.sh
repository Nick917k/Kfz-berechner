
#!/bin/env bash

set -e

g++ *.cpp -o berechner_linux64
strip berechner_linux64
g++ -m32 *.cpp -o berechner_linux32
strip berechner_linux32
x86_64-w64-mingw32-g++ *.cpp  -static -o berechner_win64.exe
x86_64-w64-mingw32-strip berechner_win64.exe
i686-w64-mingw32-g++ *.cpp -static -o berechner_win32.exe
i686-w64-mingw32-strip berechner_win32.exe

