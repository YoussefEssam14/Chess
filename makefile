CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude

COMMON_SRCS = $(wildcard src/Common/*.c)
GUI_SRCS = $(wildcard src/Gui/*.c)
CONSOLE_SRCS = $(wildcard src/Console/*.c)
HEADERS = $(wildcard include/*.h)

ifeq ($(OS),Windows_NT)
	WINDRES = windres
	GUI_TARGET = ChessGUI.exe
	CONSOLE_TARGET = ChessConsole.exe
	ICON_RC = icon.rc
	ICON_RES = icon.res

	SDL_CFLAGS = -DSDL_MAIN_HANDLED \
		-Ithirdparty/SDL2-2.24.0/x86_64-w64-mingw32/include/SDL2 \
		-Ithirdparty/SDL2-2.24.0/x86_64-w64-mingw32/include \
		-Ithirdparty/SDL2_image-2.7.1/x86_64-w64-mingw32/include/SDL2 \
		-Ithirdparty/SDL2_image-2.7.1/x86_64-w64-mingw32/include \
		-Ithirdparty/SDL2_mixer-2.8.1/x86_64-w64-mingw32/include/SDL2 \
		-Ithirdparty/SDL2_mixer-2.8.1/x86_64-w64-mingw32/include \
		-Ithirdparty/SDL2_ttf-2.24.0/x86_64-w64-mingw32/include/SDL2 \
		-Ithirdparty/SDL2_ttf-2.24.0/x86_64-w64-mingw32/include

	SDL_LDFLAGS = \
		-Lthirdparty/SDL2-2.24.0/x86_64-w64-mingw32/lib \
		-Lthirdparty/SDL2_image-2.7.1/x86_64-w64-mingw32/lib \
		-Lthirdparty/SDL2_mixer-2.8.1/x86_64-w64-mingw32/lib \
		-Lthirdparty/SDL2_ttf-2.24.0/x86_64-w64-mingw32/lib

	SDL_LIBS = -lSDL2 -lSDL2main -lSDL2_image -lSDL2_mixer -lSDL2_ttf
else
	GUI_TARGET = ChessGUI
	CONSOLE_TARGET = ChessConsole
	ICON_RES =

	SDL_CFLAGS = $(shell pkg-config --cflags sdl2 SDL2_image SDL2_mixer SDL2_ttf 2>/dev/null || sdl2-config --cflags 2>/dev/null)
	SDL_LDFLAGS =
	SDL_LIBS = $(shell pkg-config --libs sdl2 SDL2_image SDL2_mixer SDL2_ttf 2>/dev/null || echo "-lSDL2 -lSDL2_image -lSDL2_mixer -lSDL2_ttf")
endif

all: $(GUI_TARGET) $(CONSOLE_TARGET)

ifeq ($(OS),Windows_NT)
$(ICON_RES): $(ICON_RC)
	@$(WINDRES) $(ICON_RC) -O coff -o $(ICON_RES)
	@echo "Icon built successfully"
endif

$(GUI_TARGET): $(COMMON_SRCS) $(GUI_SRCS) $(HEADERS) $(ICON_RES)
	@$(CC) $(CFLAGS) $(SDL_CFLAGS) $(COMMON_SRCS) $(GUI_SRCS) $(ICON_RES) -o $(GUI_TARGET) $(SDL_LDFLAGS) $(SDL_LIBS)
	@echo "GUI executable built successfully"

$(CONSOLE_TARGET): $(COMMON_SRCS) $(CONSOLE_SRCS) $(HEADERS) $(ICON_RES)
	@$(CC) $(CFLAGS) $(COMMON_SRCS) $(CONSOLE_SRCS) $(ICON_RES) -o $(CONSOLE_TARGET)
	@echo "Console executable built successfully"

run-GUI: $(GUI_TARGET)
	@echo "Running Chess GUI..."
	@./$(GUI_TARGET)
	@echo "Game closed. Thank you for playing!"

run-Console: $(CONSOLE_TARGET)
	@echo "Running Chess Console..."
	@./$(CONSOLE_TARGET)
	@echo "Game closed. Thank you for playing!"

clean:
	@rm -f ChessGUI ChessConsole ChessGUI.exe ChessConsole.exe icon.res icon.o
	@echo "Cleaned build files"

.PHONY: all run-GUI run-Console clean