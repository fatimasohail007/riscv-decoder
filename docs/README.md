# RISC-V RV32I Instruction Decoder

**Author:** Fatima Irfan Sohail (2023-EE-155)
**Course:** MEDS Lab Summer Training Programme 2026 (Module 2)

## Project Description
This project implements a RISC-V RV32I Instruction Decoder in C. It is a command-line tool that acts as the front-end of a CPU simulator by reading a hex file containing 32-bit machine code, extracting the instruction fields, and printing the corresponding human-readable assembly language.

The decoder successfully identifies and formats R-type, I-type (Arithmetic, Load, and `jalr`), S-type, B-type, U-type, and J-type instructions.

## Build Instructions
This project is built using a custom `Makefile` and is designed for Linux/Ubuntu environments. To compile the project, navigate to the root directory of the repository and run:

```bash
# Compile the standard executable
make all

# Compile and run with memory leak checking (requires Valgrind)
make valgrind

# Clean build artifacts
make clean