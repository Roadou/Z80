cmake_minimum_required (
    VERSION 3.15
)

project ( Z80
    VERSION 0.2
    LANGUAGES C
)

include_directories (
    include
)

add_executable ( a.out
    src/cpu.c
    src/log.c
    src/main.c
    src/helper.c
)