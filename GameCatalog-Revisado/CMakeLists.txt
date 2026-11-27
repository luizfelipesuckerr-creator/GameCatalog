
cmake_minimum_required(VERSION 3.20)

project(GameCatalog C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_executable(GameCatalog
        main.c
        jogo.c
)

if (CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(GameCatalog PRIVATE -Wall -Wextra -Wpedantic)
endif()
