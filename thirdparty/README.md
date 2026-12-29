# Third-party Libraries

This repository doesn't include any third-party libraries.

Instead, third-party libraries are expected to be either installed on the system or placed under this directory on compilation and are dynamically linked to the final program.

Header files should be placed under `include/` and shared library files should be placed under `lib/`.

Currently, the following dependencies are required:

- Interpreter: SDL3
- Disassembler: N/A
- Configure Program: SDL3 and Raygui (Raylib)
