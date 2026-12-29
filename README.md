# Scuffed-Chip-8
A proof-of-concept Chip-8 emulator/interpreter built in C using SDL3 and Raylib.

**NOTE:** Some Chip-8 games use an extended Chip-8 implementation which is not fully supported by this interpreter.

**NOTE:** Audio is currently not implemented in this interpreter.

![Chip-8 Interpreter Demo](./screenshots/demo.png)
![Disassembler Demo](./screenshots/disassembly.png)

# Running
Releases of the program are located at https://fractured-sky.itch.io/scuffed-chip-8.

In these builds, an interpreter, configure program, and a disassembler are provided.

## Interpreter
To run the interpreter, simply run the "Chip8" program, select a Chip-8 file, and the program should start running.

By default, the interpreter maps the Chip-8 keypad to:
1 2 3 4
Q W E R
A S D F
Z X C V

Typically, the 2QES keys are used as directional input keys in Chip-8 programs.

## Configure Program
To run the configure program, simply run the "Configure-Chip8" program. When the program is closed, the set configuration is automatically saved.

**NOTE:** Currently, only rebinding the 2QES keys is supported in the configure program.

## Disassembler
To run the disassembler, in the terminal, run the "Disassemble-Chip8" program with a Chip-8 file. The program's assembly should appear in the terminal.

If needed, this output can be saved to a file by redirecting the output with the following command:

```sh
./Disassemble-Chip8 PATH_TO_CHIP8.c8 > disassembly.txt
```

# Building
CMake with GCC is the primary way to build this project.

Currently, the following dependencies are required for the three programs:

- Interpreter: SDL3
- Disassembler: N/A
- Configure Program: SDL3 and Raygui (Raylib)

These dependencies need to either be installed on the system or be placed in the `thirdparty/include` (header files) and `thirdparty/lib` (shared library files) folders.

To build into the `build/` folder:

```sh
mkdir build
cmake -B build/
cmake --build build/
```

Additional flags can also be specified to change how the program is built:

- `DEBUG`: Adds debug flags, such as debug information
- `RELEASE`: Adds additional optimization flags, such as the `O3` flag
