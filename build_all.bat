@echo off
echo ====================================================================
echo   BUILDING ALL DSA PROJECTS (Task 1 and Task 2 - CLI + Win32 GUI)
echo ====================================================================
echo.

set GCC_PATH=C:\w64devkit\w64devkit\bin\gcc.exe
if not exist "%GCC_PATH%" (
    set GCC_PATH=gcc
)

echo [1/4] Compiling Task 1 CLI: moisture_compiler.exe...
cd Task1_Moisture_Rule_Compiler
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -o moisture_compiler.exe main.c moisture_ast.c
if %errorlevel% neq 0 (
    echo [ERROR] Task 1 CLI compilation failed!
    cd ..
    pause
    exit /b %errorlevel%
)

echo [2/4] Compiling Task 1 Win32 GUI: moisture_compiler_gui.exe...
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -mwindows -o moisture_compiler_gui.exe gui_main.c moisture_ast.c -lgdi32 -luser32
if %errorlevel% neq 0 (
    echo [ERROR] Task 1 GUI compilation failed!
    cd ..
    pause
    exit /b %errorlevel%
)
cd ..
echo [SUCCESS] Task 1 CLI and GUI built!
echo.

echo [3/4] Compiling Task 2 CLI: converter.exe...
cd Task2_Infix_Postfix_Prefix
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -o converter.exe main.c converter.c stack.c -lm
if %errorlevel% neq 0 (
    echo [ERROR] Task 2 CLI compilation failed!
    cd ..
    pause
    exit /b %errorlevel%
)

echo [4/4] Compiling Task 2 Win32 GUI: converter_gui.exe...
"%GCC_PATH%" -Wall -Wextra -std=c99 -O2 -mwindows -o converter_gui.exe gui_main.c converter.c stack.c -lm -lgdi32 -luser32
if %errorlevel% neq 0 (
    echo [ERROR] Task 2 GUI compilation failed!
    cd ..
    pause
    exit /b %errorlevel%
)
cd ..
echo [SUCCESS] Task 2 CLI and GUI built!
echo.
echo ====================================================================
echo   ALL 4 TARGETS BUILT SUCCESSFULLY!
echo   - Task 1 GUI: Task1_Moisture_Rule_Compiler\moisture_compiler_gui.exe
echo   - Task 2 GUI: Task2_Infix_Postfix_Prefix\converter_gui.exe
echo   - Launchers : run_task1.bat  /  run_task2.bat
echo ====================================================================
