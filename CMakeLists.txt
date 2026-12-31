cmake_minimum_required(VERSION 3.23)
project(ScuffedChip8 LANGUAGES C)

option(DEBUG "Enables debug flags" FALSE)
option(RELEASE "Enables optimization flags" TRUE)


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
target_include_directories(Chip8
    PRIVATE
        thirdparty/include
)
target_link_directories(Chip8
    PRIVATE
        thirdparty/lib
)
target_link_libraries(Chip8
    PRIVATE SDL3
)

target_compile_options(Chip8 PRIVATE -Wall)
if(DEBUG)
    target_compile_options(Chip8 PRIVATE -g -fsanitize=address)
    target_link_options(Chip8 PRIVATE -fsanitize=address)
elseif(RELEASE)
    target_compile_options(Chip8 PRIVATE -O3)
endif()


add_executable(Callback-Chip8)
target_sources(Callback-Chip8
    PRIVATE
        src/callback_main.c
        src/config.c
        src/file_input.c
        src/chip8.c
        src/input.c
        src/sprites.c
        src/interpreter/interpreter.c
        src/disassembler/disassemble.c
)
target_include_directories(Callback-Chip8
    PRIVATE
        thirdparty/include
)
target_link_directories(Callback-Chip8
    PRIVATE
        thirdparty/lib
)
target_link_libraries(Callback-Chip8
    PRIVATE SDL3
)

target_compile_options(Callback-Chip8 PRIVATE -Wall)
if(DEBUG)
    target_compile_options(Callback-Chip8 PRIVATE -g -fsanitize=address)
    target_link_options(Callback-Chip8 PRIVATE -fsanitize=address)
elseif(RELEASE)
    target_compile_options(Callback-Chip8 PRIVATE -O3)
endif()


add_executable(Disassemble-Chip8)
target_sources(Disassemble-Chip8
    PRIVATE
        src/disassemble_main.c
        src/chip8.c
        src/sprites.c
        src/disassembler/disassemble.c
)
target_include_directories(Disassemble-Chip8
    PRIVATE
        thirdparty/include
)
target_link_directories(Disassemble-Chip8
    PRIVATE
        thirdparty/lib
)

target_compile_options(Disassemble-Chip8 PRIVATE -Wall)
if(DEBUG)
    target_compile_options(Disassemble-Chip8 PRIVATE -g -fsanitize=address)
    target_link_options(Disassemble-Chip8 PRIVATE -fsanitize=address)
elseif(RELEASE)
    target_compile_options(Chip8 PRIVATE -O3)
endif()


add_executable(Configure-Chip8)
target_sources(Configure-Chip8
    PRIVATE
        src/config_editor/main.c
        src/config.c
        src/input.c
)
target_include_directories(Configure-Chip8
    PRIVATE
        thirdparty/include
)
target_link_directories(Configure-Chip8
    PRIVATE
        thirdparty/lib
)
target_link_libraries(Configure-Chip8
    PRIVATE SDL3 raylib m
)
if(WIN32)
    target_link_libraries(Configure-Chip8
        PRIVATE winmm gdi32
    )
endif()

target_compile_options(Configure-Chip8 PRIVATE -Wall)
if(DEBUG)
    target_compile_options(Configure-Chip8 PRIVATE -g -fsanitize=address)
    target_link_options(Configure-Chip8 PRIVATE -fsanitize=address)
elseif(RELEASE)
    target_compile_options(Configure-Chip8 PRIVATE -O3)
endif()


set_target_properties(Chip8 PROPERTIES INSTALL_RPATH "$ORIGIN")
set_target_properties(Disassemble-Chip8 PROPERTIES INSTALL_RPATH "$ORIGIN")
set_target_properties(Configure-Chip8 PROPERTIES INSTALL_RPATH "$ORIGIN")
install(TARGETS Chip8 Disassemble-Chip8 Configure-Chip8 DESTINATION bin)
