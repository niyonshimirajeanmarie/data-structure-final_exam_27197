@echo off
set GCC_PATH=C:\w64devkit\w64devkit\bin\gcc.exe
if not exist "%GCC_PATH%" set GCC_PATH=gcc
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -o converter.exe main.c converter.c stack.c -lm
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -mwindows -o converter_gui.exe gui_main.c converter.c stack.c -lm -lgdi32 -luser32
echo Build complete: converter.exe and converter_gui.exe
