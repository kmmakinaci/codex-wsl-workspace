cmake_minimum_required(VERSION 3.15)
project(CodexWorkspace LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

add_executable(codex-c
    src/main.c
    src/app/tcp_echo.c
    src/diag/net_diag.c
    src/net/net_manager.c
    src/platform/psoc6_ethif.c
)

target_include_directories(codex-c PRIVATE
    src
    src/app
    src/diag
    src/net
    src/platform
)
