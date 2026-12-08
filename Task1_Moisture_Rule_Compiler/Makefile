CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
CLI_TARGET = moisture_compiler.exe
GUI_TARGET = moisture_compiler_gui.exe

all: $(CLI_TARGET) $(GUI_TARGET)

$(CLI_TARGET): main.c moisture_ast.c moisture_ast.h
	$(CC) $(CFLAGS) -o $(CLI_TARGET) main.c moisture_ast.c

$(GUI_TARGET): gui_main.c moisture_ast.c moisture_ast.h
	$(CC) $(CFLAGS) -mwindows -o $(GUI_TARGET) gui_main.c moisture_ast.c -lgdi32 -luser32

test: $(CLI_TARGET)
	./$(CLI_TARGET) --auto

clean:
	del /f /q $(CLI_TARGET) $(GUI_TARGET) *.o 2>nul || rm -f $(CLI_TARGET) $(GUI_TARGET) *.o
