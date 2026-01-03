TARGET  := space_invaders
CC      := gcc
SRC_DIR := src
OBJ_DIR := build
INC_DIR := include

# --- Important: find pkg-config files installed in /usr/local ---
PKG_CONFIG_PATH := /usr/local/lib/pkgconfig:/usr/local/share/pkgconfig:$(PKG_CONFIG_PATH)
export PKG_CONFIG_PATH

CSTD := -std=c99
WARN := -Wall -Wextra -Wpedantic

# SDL3 + SDL3_image (pkg-config name is "sdl3-image")
SDL_CFLAGS := $(shell pkg-config --cflags sdl3 sdl3-image)
SDL_LIBS   := $(shell pkg-config --libs   sdl3 sdl3-image)

NCURSES_LIBS := -lncurses

# Good practice: CPPFLAGS for includes/defines, CFLAGS for warnings/std, LDLIBS for libs
CPPFLAGS := -I./$(INC_DIR) $(SDL_CFLAGS) -MMD -MP
CFLAGS   := $(CSTD) $(WARN)
LDLIBS   := $(NCURSES_LIBS) $(SDL_LIBS) -lm

SRCS := $(wildcard $(SRC_DIR)/*.c)
OBJS := $(patsubst $(SRC_DIR)/%.c,$(OBJ_DIR)/%.o,$(SRCS))
DEPS := $(OBJS:.o=.d)

all: $(TARGET)

$(TARGET): $(OBJ_DIR) $(OBJS)
	$(CC) $(OBJS) -o $@ $(LDLIBS)

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

run: all
	./$(TARGET)

run-ncurses: all
	./$(TARGET) --ncurses

run-sdl: all
	./$(TARGET) --sdl

clean:
	rm -rf $(OBJ_DIR) $(TARGET)

valgrind: all
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./$(TARGET) --ncurses

check-deps:
	@echo "PKG_CONFIG_PATH = $(PKG_CONFIG_PATH)"
	@echo "SDL_CFLAGS      = $(SDL_CFLAGS)"
	@echo "SDL_LIBS        = $(SDL_LIBS)"
	@echo "CPPFLAGS        = $(CPPFLAGS)"
	@echo "CFLAGS          = $(CFLAGS)"
	@echo "LDLIBS          = $(LDLIBS)"

-include $(DEPS)

.PHONY: all run run-ncurses run-sdl clean valgrind check-deps
