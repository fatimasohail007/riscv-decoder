#include "../include/common.h"
#include "../include/decoder.h"
#include "../include/memory.h"

#define MEMORY_SIZE 65536 // 64KB 

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <hex_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    uint8_t *memory = calloc(MEMORY_SIZE, sizeof(uint8_t));
    if (!memory) {
        fprintf(stderr, "Memory allocation failed\n");
        return EXIT_FAILURE;
    }

    int instructions_loaded = load_hex_file(argv[1], memory, MEMORY_SIZE);
    if (instructions_loaded < 0) {
        free(memory);
        return EXIT_FAILURE;
    }

    printf("RISC-V RV32I Instruction Decoder\n");
    printf("Loaded %d instructions from %s\n\n", instructions_loaded, argv[1]);
    
    int valid_count = 0;
    int unknown_count = 0;

    for (int i = 0; i < instructions_loaded; i++) {
        uint32_t addr = i * 4;
        
        uint32_t raw_inst = (memory[addr+3] << 24) | 
                            (memory[addr+2] << 16) | 
                            (memory[addr+1] << 8)  | 
                             memory[addr+0];

        decoded_instr_t decoded;
        decode_instruction(raw_inst, &decoded);
        print_assembly(addr, raw_inst, &decoded);

        if (decoded.type == 'X') unknown_count++;
        else valid_count++;
    }

    printf("\nDecoded %d instructions (%d valid, %d unknown)\n", 
           instructions_loaded, valid_count, unknown_count);

    free(memory); 
    return EXIT_SUCCESS;
}