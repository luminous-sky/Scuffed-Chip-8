cmake_minimum_required(VERSION 3.23)
project(ScuffedChip8 LANGUAGES C)

option(DEBUG "Enables debug flags" FALSE)


add_executable(Chip8)
target_sources(Chip8
    PRIVATE
        src/main.c
        src/config.c
        src/file_input.c
        src/chip8.c
        src/input.c
        src/sprites.c
        src/interpreter/interpreter.c
        src/disassembler/disassemble.c
)
target_link_libraries(Chip8
    PRIVATE SDL3
)

target_compile_options(Chip8 PRIVATE -Wall)
if(DEBUG)
    target_compile_options(Chip8 PRIVATE -g -fsanitize=address)
    target_link_options(Chip8 PRIVATE -fsanitize=address)
endif()


add_executable(Disassemble-Chip8)
target_sources(Disassemble-Chip8
    PRIVATE
        src/disassemble_main.c
        src/chip8.c
        src/sprites.c
        src/disassembler/disassemble.c
)

target_compile_options(Disassemble-Chip8 PRIVATE -Wall)
if(DEBUG)
    target_compile_options(Disassemble-Chip8 PRIVATE -g -fsanitize=address)
    target_link_options(Disassemble-Chip8 PRIVATE -fsanitize=address)
endif()
