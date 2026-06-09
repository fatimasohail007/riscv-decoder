#ifndef DECODER_H
#define DECODER_H

#include "common.h"

// Enums for opcodes [cite: 526, 527]
typedef enum {
    OP_R_TYPE   = 0x33,
    OP_I_ARITH  = 0x13,
    OP_LOAD     = 0x03,
    OP_STORE    = 0x23,
    OP_BRANCH   = 0x63,
    OP_JAL      = 0x6F,
    OP_JALR     = 0x67,
    OP_LUI      = 0x37,
    OP_AUIPC    = 0x17
} opcode_t;

// Struct to hold decoded instruction [cite: 470, 479, 1152]
typedef struct {
    uint32_t opcode;
    uint32_t rd;
    uint32_t funct3;
    uint32_t rs1;
    uint32_t rs2;
    uint32_t funct7;
    int32_t imm;
    char mnemonic[16];
    char type; // 'R', 'I', 'S', 'B', 'U', 'J', or 'X' for unknown
} decoded_instr_t;

void decode_instruction(uint32_t inst, decoded_instr_t *decoded);
void print_assembly(uint32_t addr, uint32_t raw_inst, const decoded_instr_t *decoded);

#endif // DECODER_H