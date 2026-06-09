---

### `docs/DESIGN.md`

```markdown
# RISC-V Decoder Design Document

## Architecture Overview
The project is organized into a modular, multi-file C structure to separate concerns and maintain clean code.
* **`main.c`**: Handles command-line argument parsing, memory allocation, and the main execution loop.
* **`memory.c`**: Manages the simulated CPU memory and hex file loading.
* **`decoder.c`**: Contains the core logic for bit manipulation, instruction identification, and string formatting.

## Memory Subsystem
The simulated memory is a 64KB zero-initialized array allocated dynamically on the heap using `calloc()`. The `load_hex_file` function reads 32-bit hex strings line-by-line using `fgets()` and `strtoul()`. 

Crucially, the RISC-V architecture is little-endian. When loading the hex values into our simulated byte-addressable memory array, the 32-bit words are broken down into bytes and stored with the least significant byte at the lowest address. They are reconstructed using bitwise OR shifts before decoding.

## Instruction Decoding Logic
The core of the decoding logic relies on standard C bitwise operations to mimic hardware multiplexing and wire routing.
1. **Bit Extraction:** A C macro `#define EXTRACT_BITS(val, high, low)` is used to isolate specific bit fields (like `opcode`, `rd`, `funct3`, etc.).
2. **Data Modeling:** Once extracted, these fields are populated into a centralized `decoded_instr_t` struct[cite: 468, 470]. This provides a clean interface for passing the instruction state between the decoding logic and the printing logic.
3. **Opcode Dispatch:** A large `switch` statement routes the instruction based on its 7-bit opcode to the appropriate formatting logic (R, I, S, B, U, J). 
4. **Sign Extension:** Immediates in RISC-V are frequently negative. A custom `#define SIGN_EXTEND(val, bit_width)` macro ensures that the extracted immediate bits correctly replicate their sign bit out to 32 bits before being cast to a signed `int32_t`.

## Error Handling
The decoder is designed to be robust against malformed or unsupported instructions. If an opcode or `funct3`/`funct7` combination is not recognized, the `type` is set to `'X'` and the mnemonic defaults to `"UNKNOWN"`. The program gracefully logs this without causing a segmentation fault and continues decoding the rest of the memory. All dynamically allocated memory is strictly managed and freed before program exit, ensuring zero memory leaks.