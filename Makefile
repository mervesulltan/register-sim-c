CC      = gcc
CFLAGS  = -Wall -Wextra -Wpedantic -std=c11 -Iinclude

LIB_SRC = $(wildcard src/*.c)
HEADERS = $(wildcard include/*.h)
BUILD   = build

ifeq ($(OS),Windows_NT)
    MKDIR    = if not exist $(BUILD) mkdir $(BUILD)
    RMDIR    = if exist $(BUILD) rmdir /s /q $(BUILD)
    RUN_BITS = $(BUILD)\test_bits.exe
else
    MKDIR    = mkdir -p $(BUILD)
    RMDIR    = rm -rf $(BUILD)
    RUN_BITS = ./$(BUILD)/test_bits.exe
endif

.PHONY: all test clean

all: $(BUILD)/test_bits.exe

$(BUILD)/%.exe: tests/%.c $(LIB_SRC) $(HEADERS)
	$(MKDIR)
	$(CC) $(CFLAGS) $(LIB_SRC) $< -o $@

test: all
	$(RUN_BITS)

clean:
	$(RMDIR)