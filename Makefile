CC      := gcc
CFLAGS  := -std=c11 -Wall -Wextra -O2
BIN_DIR := bin

DIRS    := Arrays Backtracking Benchmarks Branch_And_Bound Dynamic_Programming \
           Graphs Greedy Linked_List Searching Sorting Stack_And_Queue \
           String_Matching Trees
SRCS    := $(wildcard */*.c)

ifeq ($(OS),Windows_NT)
	EXT := .exe
	ifeq ($(findstring sh,$(SHELL)),)
		MKDIR = if not exist "$(BIN_DIR)" mkdir "$(BIN_DIR)"
		RM    = if exist "$(BIN_DIR)" rmdir /s /q "$(BIN_DIR)"
	else
		MKDIR = mkdir -p $(BIN_DIR)
		RM    = rm -rf $(BIN_DIR)
	endif
else
	EXT   :=
	MKDIR = mkdir -p $(BIN_DIR)
	RM    = rm -rf $(BIN_DIR)
endif

BINS := $(patsubst %.c,$(BIN_DIR)/%$(EXT),$(notdir $(SRCS)))

vpath %.c $(DIRS)

.PHONY: all clean list

all: $(BINS)

$(BIN_DIR)/%$(EXT): %.c
	@$(MKDIR)
	$(CC) $(CFLAGS) $< -o $@

clean:
	$(RM)

list:
	@echo $(BINS)
