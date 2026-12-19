# SunShine

SunShine is a simple game engine written in C++ using SDL3.

## Features

- Custom console commands
- Windows, Linux, and Web compatibility
- Dynamic entities and scenes

## Getting Started

### Requirements

- Linux development environment
- GCC
- CMake
- Ninja
- SDL3
- Emscripten (for Web builds)
- MinGW (for Windows builds)

### Build

```sh
git clone https://github.com/Moaiscoool/SunShine.git
cd SunShine

# Windows
./scripts/build-windows.sh

# Linux
./scripts/build-linux.sh

# Web
./scripts/build-web.sh

# All
./scripts/build-all.sh
```

### Testing

```sh
# Linux
./scripts/linux.sh

# Windows
./scripts/test-windows.sh
```

### Miscellaneous

```sh
# Push changes to Git
./scripts/push.sh

# Clean build files
./scripts/clean.sh
```
