cmake_minimum_required(VERSION 3.20)

# ==================================================
# Game Configuration
# ==================================================

set(GAME_NAME "SunShine")

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

project(${GAME_NAME}
    VERSION 0.1.0
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ==================================================
# SDL3
# ==================================================

include(FetchContent)

# Try to find SDL3 installed on the system first.
find_package(SDL3 CONFIG QUIET)

if(NOT SDL3_FOUND)

    message(STATUS "SDL3 was not found.")
    message(STATUS "Downloading SDL3...")

    FetchContent_Declare(
        SDL3
        GIT_REPOSITORY https://github.com/libsdl-org/SDL.git
        GIT_TAG release-3.2.0
        GIT_SHALLOW TRUE
    )

    set(SDL_TESTS OFF CACHE BOOL "" FORCE)
    set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
    
    # If using Emscripten, we don't want it trying to use its outdated built-in SDL ports
    if(EMSCRIPTEN)
        set(SDL_EMSCRIPTEN_USE_PORTS OFF CACHE BOOL "" FORCE)
    endif()

    FetchContent_MakeAvailable(SDL3)

    message(STATUS "SDL3 downloaded and configured.")

else()

    message(STATUS "Found system SDL3.")

endif()

# ==================================================
# Source Files
# ==================================================

file(GLOB_RECURSE ENGINE_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/engine/src/*.cpp"
)

file(GLOB_RECURSE GAME_SOURCES
    "${CMAKE_CURRENT_SOURCE_DIR}/game/src/*.cpp"
)

# ==================================================
# Engine Library
# ==================================================

add_library(GameEngine STATIC
    ${ENGINE_SOURCES}
)

# Corrected
target_include_directories(GameEngine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine/include
        ${CMAKE_CURRENT_SOURCE_DIR}/game/include
)

target_link_libraries(GameEngine
    PUBLIC
        SDL3::SDL3
)

# ==================================================
# Game Executable
# ==================================================

add_executable(${GAME_NAME} ${GAME_SOURCES}
)

target_include_directories(${GAME_NAME}
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/game/include
)

target_link_libraries(${GAME_NAME}
    PRIVATE
        GameEngine
)

# ==================================================
# Compiler Warnings
# ==================================================

if(MSVC)

    target_compile_options(GameEngine
        PRIVATE
            /W4
    )

    target_compile_options(${GAME_NAME}
        PRIVATE
            /W4
    )

else()

    target_compile_options(GameEngine
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )

    target_compile_options(${GAME_NAME}
        PRIVATE
            -Wall
            -Wextra
            -Wpedantic
    )

endif()

# ==================================================
# Output & Platform Specifics
# ==================================================

set_target_properties(${GAME_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
)

# --------------------------------------------------
# HTML / Emscripten Build Properties
# --------------------------------------------------
if(EMSCRIPTEN)
    # Tell Emscripten to generate an HTML file instead of a standard binary
    set_target_properties(${GAME_NAME} PROPERTIES SUFFIX ".html")

    # Standard WebAssembly Linker Flags
    target_link_options(${GAME_NAME} PRIVATE
        "-sWASM=1"
        "-sALLOW_MEMORY_GROWTH=1"
        "-sASSERTIONS=1"
        # Uncomment the line below if you are using a standard `while(running)` loop 
        # instead of the new SDL3 `SDL_AppIterate` callback system.
        # "-sASYNCIFY=1"
        
        # Uncomment and modify the line below to package your assets folder into the build
        # "--preload-file" "${CMAKE_CURRENT_SOURCE_DIR}/assets@/assets"
    )

# --------------------------------------------------
# MinGW DLL Copy & Static Linking Solutions
# --------------------------------------------------
elseif(MINGW)
    # 1. Statically link GCC runtimes so libgcc_s_seh-1.dll and libstdc++-6.dll aren't needed
    target_link_options(${GAME_NAME} PRIVATE "-static-libgcc" "-static-libstdc++")

    # 2. Automatically copy SDL3.dll to the executable output folder after building
    add_custom_command(TARGET ${GAME_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different$<TARGET_FILE:SDL3::SDL3>
        $<TARGET_FILE_DIR:${GAME_NAME}>
    )
endif()

# ==================================================
# Build Information
# ==================================================

message(STATUS "")
message(STATUS "======================================")
message(STATUS " Game Configuration")
message(STATUS "======================================")
message(STATUS " Game: ${GAME_NAME}")
message(STATUS " Version: ${PROJECT_VERSION}")
message(STATUS " Engine sources: ${ENGINE_SOURCES}")
message(STATUS " Game sources: ${GAME_SOURCES}")
message(STATUS "======================================")
message(STATUS "")