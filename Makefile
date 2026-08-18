#------------------------------------------------------------------------------------
# raylib C99 project Makefile
#------------------------------------------------------------------------------------

# Define project variables
PROJECT_NAME     ?= cardgame
PROJECT_VERSION  ?= 1.0
PROJECT_BUILD    ?= build

#------------------------------------------------------------------------------------
# Define default C compiler
#------------------------------------------------------------------------------------
CC = gcc

#------------------------------------------------------------------------------------
# Source files (explicit list for reproducibility)
#------------------------------------------------------------------------------------
SRC := src/main.c \
       src/core/resource.c \
       src/core/layout.c \
       src/core/screen.c \
       src/core/typography.c \
       src/core/components.c \
       src/core/sfx.c \
       src/input/input.c \
       src/render/card_draw.c \
       src/render/board_draw.c \
       src/render/hero_panel.c \
       src/render/hero_draw.c \
       src/render/hud_draw.c \
       src/render/menu_draw.c \
       src/render/overlay.c \
       src/screens/home_screen.c \
       src/screens/game_screen.c \
       src/screens/win_screen.c \
       src/screens/lose_screen.c \
       src/logic/items.c \
       src/logic/account.c \
       src/logic/level_config.c \
       src/logic/board_gen.c \
       src/logic/turn_flow.c \
       src/logic/combat.c \
       src/logic/card_effects.c \
       src/data/game_data.c \
       src/anim/anim.c

OBJ := $(patsubst src/%.c,$(PROJECT_BUILD)/%.o,$(SRC))
DEP := $(OBJ:.o=.d)

#------------------------------------------------------------------------------------
# Compiler flags
#------------------------------------------------------------------------------------
CFLAGS  := -std=c99 -Wall -Wextra -O2
CFLAGS  += -I src -I vendor/raylib -I /usr/include/cjson
CFLAGS  += -MMD -MP

#------------------------------------------------------------------------------------
# Linker flags
#------------------------------------------------------------------------------------
LDFLAGS := -L vendor/raylib
LDFLAGS += -lraylib -lcjson -lm -lpthread -ldl -lrt -lX11

#------------------------------------------------------------------------------------
# Test configuration (no raylib — logic/data/anim layers only)
#------------------------------------------------------------------------------------
TEST_CFLAGS  := -std=c99 -Wall -Wextra -g -O0
TEST_CFLAGS  += -I src -I vendor/raylib -I /usr/include/cjson
TEST_LDFLAGS := -lcriterion -lcjson -lm

TEST_SRC := tests/test_board_gen.c \
            tests/test_card_effects.c \
            tests/test_combat.c \
            tests/test_items.c \
            tests/test_turn_flow.c \
            tests/test_account.c \
            tests/test_fog.c \
            tests/test_level_config.c \
            tests/test_easing.c \
            tests/test_integration.c \
            tests/test_game_data.c

TEST_LOGIC_SRC := $(wildcard src/logic/*.c)
TEST_DATA_SRC  := $(wildcard src/data/*.c)
TEST_ANIM_SRC  := $(wildcard src/anim/*.c)
TEST_CORE_SRC  := src/core/components.c

TEST_TARGET := $(PROJECT_BUILD)/run_tests

#------------------------------------------------------------------------------------
# Targets
#------------------------------------------------------------------------------------
.PHONY: all run debug test clean format format-check

all: $(PROJECT_BUILD)/$(PROJECT_NAME)

$(PROJECT_BUILD):
	mkdir -p $(PROJECT_BUILD)

#------------------------------------------------------------------------------------
# Game build
#------------------------------------------------------------------------------------
$(PROJECT_BUILD)/$(PROJECT_NAME): $(OBJ) | $(PROJECT_BUILD)
	$(CC) $(CFLAGS) -o $@ $^ $(LDFLAGS)

$(PROJECT_BUILD)/%.o: src/%.c | $(PROJECT_BUILD)
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c -o $@ $<

#------------------------------------------------------------------------------------
# Run
#------------------------------------------------------------------------------------
run: $(PROJECT_BUILD)/$(PROJECT_NAME)
	./$(PROJECT_BUILD)/$(PROJECT_NAME)

#------------------------------------------------------------------------------------
# Debug build
#------------------------------------------------------------------------------------
debug: CFLAGS += -g -O0 -DDEBUG
debug: $(PROJECT_BUILD)/$(PROJECT_NAME)

#------------------------------------------------------------------------------------
# Tests (Criterion — auto-discovers Test() macros)
#------------------------------------------------------------------------------------
test: $(TEST_TARGET)
	./$(TEST_TARGET)

# Note: tests are run from the repo root. test_game_data.c reads
# assets/data/*.json via relative paths, so run_tests must not be
# launched from inside build/ (make test handles this).
$(TEST_TARGET): $(TEST_SRC) $(TEST_LOGIC_SRC) $(TEST_DATA_SRC) $(TEST_ANIM_SRC) $(TEST_CORE_SRC) | $(PROJECT_BUILD)
	$(CC) $(TEST_CFLAGS) -o $@ $^ $(TEST_LDFLAGS)

#------------------------------------------------------------------------------------
# Clean
#------------------------------------------------------------------------------------
clean:
	rm -rf $(PROJECT_BUILD)

#------------------------------------------------------------------------------------
# Code formatting (clang-format)
#------------------------------------------------------------------------------------
format:
	clang-format -i src/main.c src/*/*.c src/*/*.h tests/*.c

format-check:
	clang-format --dry-run --Werror src/main.c src/*/*.c src/*/*.h tests/*.c

#------------------------------------------------------------------------------------
# Include dependency files (auto-generated by -MMD -MP)
#------------------------------------------------------------------------------------
-include $(DEP)
