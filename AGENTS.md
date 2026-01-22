# AGENTS.md

This document provides project context and development guidelines for AI coding agents.

## Project Overview

breathe is a C++ terminal mindfulness breathing tool, ported from the Go project [zenta](https://github.com/e6a5/zenta). It helps developers stay focused and calm while coding, providing breathing guidance, interactive breathing anchoring, and evening reflection features.

## Tech Stack

- **Language**: C++20
- **Build System**: CMake 3.16+
- **Dependency Management**: CPM.cmake
- **CLI Parsing**: lyra 1.7.0
- **Test Framework**: boost-ext/ut v2.1.0

## Project Structure

```
breathe/
├── CMakeLists.txt          # Build configuration
├── cmake/CPM.cmake         # Dependency manager
├── src/
│   ├── main.cpp            # Entry point
│   ├── cli/                # CLI module
│   │   ├── cli.hpp
│   │   └── cli.cpp
│   ├── breathing/          # Breathing session module
│   │   ├── session.hpp
│   │   └── session.cpp
│   ├── quotes/             # Quote service module
│   │   ├── quotes.hpp
│   │   └── quotes.cpp
│   ├── reflection/         # Reflection service module
│   │   ├── reflection.hpp
│   │   └── reflection.cpp
│   ├── terminal/           # Terminal control module
│   │   ├── terminal.hpp
│   │   └── terminal.cpp
│   └── version/            # Version info
│       └── version.hpp
└── tests/                  # Unit tests
    ├── test_main.cpp
    ├── test_cli.cpp
    ├── test_quotes.cpp
    └── test_breathing.cpp
```

## Build Commands

```bash
# Configure and build
mkdir -p build && cd build
cmake ..
make

# Build and run tests
cmake -DBUILD_TESTS=ON ..
make
ctest --output-on-failure

# Clean build
rm -rf build
```

## Core Modules

### cli (Command Line Interface)
- Uses lyra library for argument parsing
- Commands: `now`, `anchor`, `reflect`, `help`, `version`
- Options: `--quick/-q`, `--extended/-e`, `--silent/-s`, `--simple`

### breathing (Breathing Session)
- Manages breathing cycles: inhale(4s) → hold(4s) → exhale(4s) → rest(4s)
- Supports simple animation (lines) and complex animation (circles)
- Anchor mode allows user to control breathing rhythm with spacebar

### quotes (Quote Service)
- Contains 25+ built-in mindfulness quotes
- Supports typewriter effect display
- Auto-parses emoji prefixes

### reflection (Reflection Service)
- Provides evening reflection guidance
- Includes instructions, reflection prompts, and closing messages

### terminal (Terminal Control)
- RAII-style cursor hider and raw mode
- Cross-platform support (Linux, macOS, Windows)
- Signal handling (Ctrl+C graceful exit)

## Code Conventions

### Naming
- Namespaces: `breathe::module_name`
- Classes: `PascalCase`
- Functions/Variables: `snake_case`
- Constants: `UPPER_SNAKE_CASE`
- Private members: suffix `_`

### File Organization
- One directory per module
- Headers `.hpp`, implementations `.cpp`
- Use `#pragma once` for header guards

### Error Handling
- Use RAII for resource management
- Graceful exit on signal interrupts, restore terminal state
- Friendly error messages when terminal doesn't support raw mode

## Testing Guidelines

Tests use boost-ext/ut framework with property-based and unit testing combined.

### Test Property Marker Format
```cpp
// Feature: breathe, Property 1: CLI argument parsing correctness
```

### Key Test Properties
1. **Property 1**: CLI argument parsing correctness
2. **Property 2**: Anchor mode state transition correctness
3. **Property 3**: Quote random selection validity
4. **Property 4**: Emoji parsing correctness
5. **Property 5**: Text wrapping correctness
6. **Property 6**: Output left padding consistency

## Reference Resources

- Spec documents: `.kiro/specs/breathe/`
  - `requirements.md` - Requirements document
  - `design.md` - Design document
  - `tasks.md` - Task list
- Reference implementation: `zenta/` - Original Go implementation

## Development Notes

1. **Cross-platform**: Code must run on Linux, macOS, and Windows
2. **Terminal compatibility**: macOS Terminal.app should auto-use simple animation mode
3. **ANSI escape sequences**: Use standard ANSI sequences for terminal control
4. **No external dependencies**: No runtime dependencies except lyra
5. **Single executable**: Final artifact is a single binary

## Common Tasks

### Adding New Quotes
Edit the `BUILTIN_QUOTES` vector in `src/quotes/quotes.cpp`.

### Modifying Breathing Cycle Duration
Modify default values in `SessionConfig` struct in `src/breathing/session.hpp`.

### Adding New Commands
1. Add `CommandType` enum value in `src/cli/cli.hpp`
2. Implement parsing and handling logic in `src/cli/cli.cpp`
3. Add corresponding test cases
