@echo off
set GCC_PATH=C:\w64devkit\w64devkit\bin\gcc.exe
if not exist "%GCC_PATH%" set GCC_PATH=gcc
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -o moisture_compiler.exe main.c moisture_ast.c
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -mwindows -o moisture_compiler_gui.exe gui_main.c moisture_ast.c -lgdi32 -luser32
echo Build complete: moisture_compiler.exe and moisture_compiler_gui.exe
