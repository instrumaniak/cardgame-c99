# C99 Port of "Drop the Volunteer"

## Overview

Port the C++17 raylib roguelike card-dungeon crawler to C99, preserving the exact same game logic and visual appearance. The C++ version lives in `../cardgame-raylib/`.

## System Dependencies

cJSON, uthash and Criterion are **used as system dependencies** (installed via the package manager, not vendored). raylib is the only vendored dependency.

- **cJSON**: `/usr/include/cjson/cJSON.h`, link with `-lcjson`
- **uthash**: `/usr/include/uthash.h` (header-only, for hash maps)
- **Criterion**: `/usr/include/criterion/criterion.h`, link with `-lcriterion`
- **GCC**: 11.4.0 (C99: `-std=c99`)
- **raylib**: Headers in `vendor/raylib/` (from C++ version)

## Coding Style

Adapted from the C++ project's `05-coding-style.md`.

| Element | Convention | Example |
|---|---|---|
| Functions | `camelCase` | `applyDamage()`, `generateBoard()` |
| Structs | `PascalCase` | `struct GameCard`, `struct PlayerState` |
| Struct members | `camelCase` | `card.width`, `hero.lifeMax` |
| Enum type | `PascalCase` | `enum CardType` |
| Enum values | `SCREAMING_SNAKE` | `CARD_TYPE_MONSTER`, `PIXELFORMAT_UNCOMPRESSED_R8G8B8` |
| Variables | `camelCase` | `screenWidth`, `cardValue` |
| Constants | `SCREAMING_SNAKE` | `MAX_HAND_SIZE`, `DESIGN_WIDTH` |
| Macros/Defines | `SCREAMING_SNAKE` | `CARD_WIDTH`, `MAX_ITEMS` |
| Float literals | Always `x.xf` | `10.0f`, `0.5f` |
| Indentation | 2 spaces, no tabs | |
| Braces | K&R / attached | Opening `{` on same line |
| Pointer | RIGHT alignment | `int *ptr`, `PlayerState *player` |
| Line length | 100 characters | |
| Comments | `// Comment` | Space after `//`, no trailing period |
| Control flow | Space after keyword | `if (condition)`, `for (int i...)` |
| Conditions | Parenthesized | `if ((a > 1) && (b < 50))` |
| Files | `snake_case.c/.h` | `game_card.c`, `game_card.h` |

### Naming Strategy

Functions use `camelCase`. Types use `PascalCase`. Enum values use `SCREAMING_SNAKE`.

```c
// Functions — camelCase
void gameInit(void);
void gameUpdate(float dt);
void gameDraw(void);
GameCard gamePlayCard(GameState *state, int row, int col, Rng *rng);
CombatResult applyDamage(int baseDamage, const PlayerState *player,
                         const GameCard *items, int itemCount);

// Structs — PascalCase
typedef struct { ... } GameCard;
typedef struct { ... } GameHero;
typedef struct { ... } GameState;

// Enums — PascalCase type, SCREAMING_SNAKE values
typedef enum {
  CARD_TYPE_MONSTER,
  CARD_TYPE_SHIELD,
  CARD_TYPE_HEAL,
  CARD_TYPE_GOLD,
  CARD_TYPE_ITEM,
  CARD_TYPE_DROP,
  CARD_TYPE_PLACE,
  CARD_TYPE_BIOME,
  CARD_TYPE_END_CARD,
} CardType;

// Constants — SCREAMING_SNAKE
const int DESIGN_WIDTH = 960;
const float CARD_ROUNDNESS = 0.08f;

// Macros — SCREAMING_SNAKE
#define CARD_WIDTH 80
#define MAX_ITEMS 32
```

### Example Code Style

```c
// src/core/types.h
#ifndef CARDGAME_CORE_TYPES_H
#define CARDGAME_CORE_TYPES_H

#include "raylib.h"

// Card types
typedef enum {
  CARD_TYPE_MONSTER = 0,
  CARD_TYPE_SHIELD,
  CARD_TYPE_HEAL,
  CARD_TYPE_GOLD,
  CARD_TYPE_ITEM,
  CARD_TYPE_DROP,
  CARD_TYPE_PLACE,
  CARD_TYPE_BIOME,
  CARD_TYPE_END_CARD,
} CardType;

// Card data structure
typedef struct {
  char slug[64];
  CardType cardType;
  int value;
  char name[128];
  char description[256];
  int spriteX;
  int spriteY;
  int spriteW;
  int spriteH;
} GameCard;

#endif // CARDGAME_CORE_TYPES_H
```

```c
// src/logic/combat.c
#include "logic/combat.h"
#include "core/slugs.h"
#include "logic/items.h"

CombatResult applyDamage(int baseDamage, const PlayerState *player,
                         const GameCard *items, int itemCount) {
  CombatResult result = { 0 };

  int damage = baseDamage + getMonsterCardModifier(items, itemCount);

  int effectiveShield = player->shield.value;

  // Shield absorption
  if (effectiveShield > 0) {
    int remaining = effectiveShield - damage;
    if (remaining < 0) {
      result.damageToPlayer = -remaining;
      result.shieldAbsorbed = effectiveShield;
      result.playerShieldRemaining = 0;
    } else {
      result.damageToPlayer = 0;
      result.shieldAbsorbed = damage;
      result.playerShieldRemaining = remaining;
    }
  } else {
    result.damageToPlayer = damage;
  }

  return result;
}
```

> **Important:** The `applyDamage` snippet above is a *style illustration only*. It is intentionally simplified. The Phase 2 port of `logic/combat.c` must reproduce the full behavior of `../cardgame-raylib/src/logic/combat.cpp`: Dragon Wing shield override, Emerald gold gain, Ring of Courage survival bonus (`dodged` and `goldGained` result fields), plus the other helpers `applyToShield`, `checkInvisibilityCloak`, `calcMaxHp`.

## Project Structure

```
cardgame-c99/
├── src/
│   ├── core/
│   │   ├── types.h
│   │   ├── constants.h
│   │   ├── colors.h
│   │   ├── slugs.h
│   │   ├── json_keys.h
│   │   ├── res_keys.h
│   │   ├── sprite_rects.h
│   │   ├── components.h / components.c
│   │   ├── entities.h
│   │   ├── resource.h / resource.c
│   │   ├── layout.h / layout.c
│   │   ├── typography.h / typography.c
│   │   ├── screen.h / screen.c
│   │   └── sfx.h / sfx.c
│   ├── screens/
│   │   ├── home_screen.h / home_screen.c
│   │   ├── game_screen.h / game_screen.c
│   │   ├── win_screen.h / win_screen.c
│   │   └── lose_screen.h / lose_screen.c
│   ├── logic/
│   │   ├── fog.h
│   │   ├── board_gen.h / board_gen.c
│   │   ├── combat.h / combat.c
│   │   ├── turn_flow.h / turn_flow.c
│   │   ├── items.h / items.c
│   │   ├── card_effects.h / card_effects.c
│   │   ├── account.h / account.c
│   │   └── level_config.h / level_config.c
│   ├── render/
│   │   ├── board_draw.h / board_draw.c
│   │   ├── card_draw.h / card_draw.c
│   │   ├── hero_draw.h / hero_draw.c
│   │   ├── hero_panel.h / hero_panel.c
│   │   ├── hud_draw.h / hud_draw.c
│   │   ├── menu_draw.h / menu_draw.c
│   │   └── overlay.h / overlay.c
│   ├── data/
│   │   └── game_data.h / game_data.c
│   ├── anim/
│   │   ├── easing.h
│   │   └── anim.c
│   ├── input/
│   │   ├── input.h
│   │   └── input.c
│   └── main.c
├── tests/
│   ├── test_board_gen.c
│   ├── test_card_effects.c
│   ├── test_combat.c
│   ├── test_items.c
│   ├── test_turn_flow.c
│   ├── test_account.c
│   ├── test_fog.c
│   ├── test_level_config.c
│   ├── test_easing.c
│   ├── test_integration.c
│   └── test_game_data.c
├── vendor/
│   └── raylib/           (copied from ../cardgame-raylib/vendor/raylib/)
├── assets/               (copied from ../cardgame-raylib/assets/)
├── build/                (gitignored — build output)
├── .clang-format
├── Makefile
├── .gitignore
└── spec.md
```

## C99 Design Patterns

### 1. Dynamic Array (replaces `std::vector`)

```c
typedef struct {
  GameCard *items;
  int count;
  int capacity;
} CardArray;

#define ARRAY_INIT(arr) do { \
  (arr).items = NULL;        \
  (arr).count = 0;           \
  (arr).capacity = 0;        \
} while (0)

#define ARRAY_FREE(arr) do { \
  free((arr).items);         \
  ARRAY_INIT(arr);           \
} while (0)

void arrayPushCard(CardArray *arr, GameCard item);
```

### 2. String Buffers (replaces `std::string`)

```c
typedef struct { char data[64]; } Slug;
typedef struct { char data[128]; } Name;
typedef struct { char data[256]; } Description;
```

### 3. HashMap (using uthash)

```c
#include "uthash.h"

typedef struct {
  Slug key;            // uthash key
  GameCard value;      // stored value
  UT_hash_handle hh;   // uthash handle
} CardRegistryEntry;

// Usage (HASH_FIND_STR is the idiomatic form for string keys):
CardRegistryEntry *reg = NULL;
CardRegistryEntry *entry;
char *searchKey = "forest";
HASH_FIND_STR(reg, searchKey, entry);
```

### 4. Screen Vtable (replaces virtual dispatch)

```c
typedef struct {
  void (*onEnter)(void *self);
  void (*onExit)(void *self);
  void (*update)(void *self, float dt);
  void (*draw)(void *self);
  void (*setSelectedHero)(void *self, const GameHero *hero);
} ScreenVtable;

typedef struct {
  ScreenVtable *vtable;
  // ...screen-specific data follows in derived structs
} ScreenBase;
```

### 5. RNG (replaces `std::mt19937`)

```c
typedef struct {
  uint32_t state;
} Rng;

void rngSeed(Rng *rng, uint32_t seed);
int rngRange(Rng *rng, int min, int max);  // [min, max] inclusive
```

### 6. cJSON Integration

```c
#include <cjson/cJSON.h>

char *readFile(const char *path);
cJSON *loadJson(const char *path);
void cardRegistryLoadFromJson(CardRegistryEntry **reg, const char *json);
```

### 7. Test Framework (Criterion)

Use [Criterion](https://criterion.readthedocs.io/) for unit testing. Auto-discovers `Test()` macros — no manual test registration needed.

```c
// tests/test_combat.c
#include <criterion/criterion.h>
#include "logic/combat.h"
#include "core/slugs.h"

Test(Combat, ApplyDamageNoShield) {
  PlayerState player = { 0 };
  player.health.current = 10;
  player.health.max = 15;
  player.shield.value = 0;

  CombatResult result = applyDamage(3, &player, NULL, 0);

  cr_assert_eq(result.damageToPlayer, 3);
  cr_assert_eq(result.shieldAbsorbed, 0);
}

Test(Combat, ApplyDamageWithShield) {
  PlayerState player = { 0 };
  player.health.current = 10;
  player.health.max = 15;
  player.shield.value = 5;

  CombatResult result = applyDamage(3, &player, NULL, 0);

  cr_assert_eq(result.damageToPlayer, 0);
  cr_assert_eq(result.shieldAbsorbed, 3);
  cr_assert_eq(result.playerShieldRemaining, 2);
}

Test(Combat, ApplyDamageKillsPlayer) {
  PlayerState player = { 0 };
  player.health.current = 2;
  player.health.max = 15;
  player.shield.value = 0;

  CombatResult result = applyDamage(5, &player, NULL, 0);

  cr_assert_eq(result.damageToPlayer, 5);
}
```

**Key Criterion APIs:**
- `Test(SuiteName, TestName)` — defines a test case
- `cr_assert_eq(a, b)` — integer equality
- `cr_assert_neq(a, b)` — integer inequality
- `cr_assert_float_eq(a, b, eps)` — float equality with epsilon
- `cr_assert_str_eq(a, b)` — string equality
- `cr_assert(cond)` — generic assertion
- `cr_assert_fail(msg)` — explicit failure

> Note: Criterion's assertion macros are prefixed with `cr_` (e.g. `cr_assert_eq`). The older, unprefixed forms (`assert_int_eq`, `assert_float_eq`, `assert_string_equal`) do NOT exist in Criterion 2.4.x and must not be used.

**Running tests:**
```bash
# Compile and run all tests in a file
# Note: -lcjson is required because src/logic/account.c uses cJSON functions.
gcc -std=c99 -g -O0 -I src -I vendor/raylib tests/test_combat.c src/logic/*.c -lcriterion -lcjson -o test_combat
./test_combat

# Or run all tests at once (Criterion auto-discovers Test() macros)
gcc -std=c99 -g -O0 -I src -I vendor/raylib tests/*.c src/logic/*.c src/data/*.c src/anim/*.c -lcriterion -lcjson -o run_tests
./run_tests
```

**Mapping from C++ doctest to Criterion:**

| doctest (C++) | Criterion (C99) |
|---|---|
| `TEST_CASE("name")` | `Test(Suite, Name)` |
| `CHECK(a == b)` | `cr_assert_eq(a, b)` |
| `CHECK(a != b)` | `cr_assert_neq(a, b)` |
| `SUBCASE("name")` | `cr_test_suite()` (subtests) |

## Implementation Phases

### Phase 0: Project Setup
- Create directory structure
- Copy raylib headers from `../cardgame-raylib/vendor/raylib/`
- Copy assets from `../cardgame-raylib/assets/`
- Create Makefile with C99 flags

### Phase 1: Core Types & Data Layer
- `types.h` — all enums and struct typedefs
- `constants.h` — all `#define` constants
- `colors.h` — const Color values
- `slugs.h` — const char* string constants
- `json_keys.h`, `res_keys.h`, `sprite_rects.h`
- `data/game_data.h/c` — cJSON-based JSON loading
- uthash-based registries (CardRegistry, ItemRegistry, HeroRegistry, LevelRegistry, BiomeRegistry)

### Phase 2: Logic Layer (no raylib linking)

Pure C — depends only on raylib *headers* via `core/types.h` (which includes `raylib.h` for `Color`/`Rectangle`/etc.); it must never call raylib functions or link `-lraylib`.

- `logic/account.h/c` — save/load with cJSON
- `logic/combat.h/c` — damage calculations
- `logic/items.h/c` — item modifiers and combos
- `logic/card_effects.h/c` — card effect dispatch
- `logic/turn_flow.h/c` — turn sequence
- `logic/board_gen.h/c` — board generation
- `logic/level_config.h/c` — level configs
- `logic/fog.h` — inline fog functions

### Phase 3: Render Layer + Animation
- `core/resource.h/c` — ResourceManager
- `core/layout.h/c` — letterbox scaling
- `core/typography.h/c` — font rendering
- `core/sfx.h/c` — sound effects
- `anim/easing.h` + `anim/anim.c`
- All `render/*.h/c` files

### Phase 4: Screens + Main
- `core/screen.h/c` — ScreenManager with vtable
- `core/components.h/c` — AnimState
- `core/entities.h` — entity structs
- `screens/home_screen.h/c`
- `screens/game_screen.h/c`
- `screens/win_screen.h/c`
- `screens/lose_screen.h/c`
- `input/input.h/c`
- `main.c`

### Phase 5: Tests
- Port all 10 test files using Criterion (`Test()` macros)
- No manual test registration needed — Criterion auto-discovers tests
- Logic tests (`test_combat.c`, `test_items.c`, etc.) compile against `src/logic/*.c`
- Data tests (`test_game_data.c`) compile against `src/data/*.c` and `src/logic/*.c`
- Integration tests compile against logic + data + anim layers

### Phase 6: Build & Verify
- Compile with `gcc -std=c99 -Wall -Wextra -O2`
- Run tests
- Fix any issues

## Build Commands

### Makefile

Based on the raylib-project-creator and raylib-game-template patterns. Full Makefile:

```makefile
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
$(TEST_TARGET): $(TEST_SRC) $(TEST_LOGIC_SRC) $(TEST_DATA_SRC) $(TEST_ANIM_SRC) | $(PROJECT_BUILD)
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
```

### Key Design Decisions

| Pattern | Source | Rationale |
|---|---|---|
| `build/` output directory | raylib-project-creator, C++ version | Clean separation of artifacts |
| Explicit `SRC` list | raylib-game-template | Reproducible builds, no glob surprises |
| `-MMD -MP` dependency tracking | CapsCollective starter | Auto-recompile on header changes |
| `-I vendor/raylib` | raylib-project-creator | Raylib headers live in vendor |
| `TEST_*` separate vars | C++ cardgame Makefile | Tests compile independently |
| `format` / `format-check` | C++ cardgame Makefile | clang-format enforcement |
| `-include $(DEP)` | CapsCollective starter | Automatic dependency resolution |

### Build Commands Summary

```bash
make              # Release build → build/cardgame
make run          # Build and run
make debug        # Debug build (-g -O0 -DDEBUG)
make test         # Run Criterion tests → build/run_tests
make clean        # Remove build/
make format       # Auto-format with clang-format
make format-check # Check formatting without modifying
```

## .clang-format

Enforces standard C coding conventions. Adapted from the C++ project's `.clang-format`.

```yaml
---
Language: C
BasedOnStyle: LLVM

# 2-space indent
IndentWidth: 2
ContinuationIndentWidth: 2

# K&R braces
BreakBeforeBraces: Attach

# Line length
ColumnLimit: 100

# Short forms
AllowShortFunctionsOnASingleLine: Empty
AllowShortIfStatementsOnASingleLine: Never
AllowShortLoopsOnASingleLine: false

# Alignment
AlignAfterOpenBracket: BlockIndent
BinPackArguments: false
BinPackParameters: false
AlignConsecutiveAssignments: false
AlignConsecutiveDeclarations: false
AlignOperands: Align
AlignTrailingComments: true

# Spacing
SpaceAfterCStyleCast: false
SpaceBeforeAssignmentOperators: true
SpaceBeforeParens: ControlStatements
SpaceInEmptyParentheses: false

# Includes (don't reorder — C projects are sensitive to include order)
SortIncludes: Never
IncludeBlocks: Preserve

# Pointer alignment (right = pointer belongs to the variable)
DerivePointerAlignment: false
PointerAlignment: Right

# Penalty settings (encourage short functions)
PenaltyBreakAssignment: 2
PenaltyBreakBeforeFirstCallParameter: 19
PenaltyBreakComment: 300
PenaltyBreakFirstLessLess: 120
PenaltyBreakString: 1000
```

### Key Settings Explained

| Setting | Value | Convention |
|---|---|---|
| `BreakBeforeBraces` | `Attach` | K&R style — opening `{` on same line |
| `IndentWidth` | `2` | 2 spaces, no tabs |
| `SpaceBeforeParens` | `ControlStatements` | `if (condition)`, `for (...)` |
| `PointerAlignment` | `Right` | `int *ptr` not `int* ptr` |
| `ColumnLimit` | `100` | Line width limit |
| `BinPackArguments` | `false` | One argument per line when wrapping |
| `BinPackParameters` | `false` | One parameter per line when wrapping |
| `SortIncludes` | `Never` | Don't reorder includes |

### Usage

```bash
make format       # Auto-format all source files
make format-check # Check formatting without modifying (CI)
```

## Scope

- ~35 `.c` files + ~35 `.h` files
- ~9,000-11,000 lines of C99 code
- ~3,000 lines of tests (Criterion)
- External deps: `cJSON` (-lcjson), `uthash` (header-only), `Criterion` (-lcriterion), `raylib` (-lraylib)

## .gitignore

```
build/
*.o
*.d
*.swp
*.swo
*~
.DS_Store
```
