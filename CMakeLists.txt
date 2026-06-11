cmake_minimum_required(VERSION 3.15)
project(CodexWorkspace LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(codex-c
    src/main.c
)
