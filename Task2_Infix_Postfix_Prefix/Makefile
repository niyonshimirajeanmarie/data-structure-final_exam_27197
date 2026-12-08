CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -O2
LDFLAGS = -lm
CLI_TARGET = converter.exe
GUI_TARGET = converter_gui.exe

all: $(CLI_TARGET) $(GUI_TARGET)

$(CLI_TARGET): main.c converter.c stack.c converter.h stack.h
	$(CC) $(CFLAGS) -o $(CLI_TARGET) main.c converter.c stack.c $(LDFLAGS)

$(GUI_TARGET): gui_main.c converter.c stack.c converter.h stack.h
	$(CC) $(CFLAGS) -mwindows -o $(GUI_TARGET) gui_main.c converter.c stack.c $(LDFLAGS) -lgdi32 -luser32

test: $(CLI_TARGET)
	./$(CLI_TARGET) --auto

clean:
	del /f /q $(CLI_TARGET) $(GUI_TARGET) *.o 2>nul || rm -f $(CLI_TARGET) $(GUI_TARGET) *.o
