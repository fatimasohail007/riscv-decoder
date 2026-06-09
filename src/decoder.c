#include "../include/decoder.h"
#include <string.h>

void decode_instruction(uint32_t inst, decoded_instr_t *decoded) {
    
    decoded->opcode = EXTRACT_BITS(inst, 6, 0);
    decoded->rd     = EXTRACT_BITS(inst, 11, 7);
    decoded->funct3 = EXTRACT_BITS(inst, 14, 12);
    decoded->rs1    = EXTRACT_BITS(inst, 19, 15);
    decoded->rs2    = EXTRACT_BITS(inst, 24, 20);
    decoded->funct7 = EXTRACT_BITS(inst, 31, 25);
    
    switch (decoded->opcode) {
   case OP_R_TYPE:
            decoded->type = 'R';
            if      (decoded->funct3 == 0x0 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "add");
            else if (decoded->funct3 == 0x0 && decoded->funct7 == 0x20) strcpy(decoded->mnemonic, "sub");
            else if (decoded->funct3 == 0x1 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "sll");
            else if (decoded->funct3 == 0x2 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "slt");
            else if (decoded->funct3 == 0x3 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "sltu");
            else if (decoded->funct3 == 0x4 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "xor");
            else if (decoded->funct3 == 0x5 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "srl");
            else if (decoded->funct3 == 0x5 && decoded->funct7 == 0x20) strcpy(decoded->mnemonic, "sra");
            else if (decoded->funct3 == 0x6 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "or");
            else if (decoded->funct3 == 0x7 && decoded->funct7 == 0x00) strcpy(decoded->mnemonic, "and");
            else strcpy(decoded->mnemonic, "UNKNOWN");
            break;

    case OP_I_ARITH:
            decoded->type = 'I';
            decoded->imm = SIGN_EXTEND(EXTRACT_BITS(inst, 31, 20), 12);
            if      (decoded->funct3 == 0x0) strcpy(decoded->mnemonic, "addi");
            else if (decoded->funct3 == 0x2) strcpy(decoded->mnemonic, "slti");
            else if (decoded->funct3 == 0x3) strcpy(decoded->mnemonic, "sltiu");
            else if (decoded->funct3 == 0x4) strcpy(decoded->mnemonic, "xori");
            else if (decoded->funct3 == 0x6) strcpy(decoded->mnemonic, "ori");
            else if (decoded->funct3 == 0x7) strcpy(decoded->mnemonic, "andi");
            // For shift instructions, the top 7 bits of the immediate act as a funct7 [cite: 1139]
            else if (decoded->funct3 == 0x1 && decoded->funct7 == 0x00) { strcpy(decoded->mnemonic, "slli"); decoded->imm &= 0x1F; }
            else if (decoded->funct3 == 0x5 && decoded->funct7 == 0x00) { strcpy(decoded->mnemonic, "srli"); decoded->imm &= 0x1F; }
            else if (decoded->funct3 == 0x5 && decoded->funct7 == 0x20) { strcpy(decoded->mnemonic, "srai"); decoded->imm &= 0x1F; }
            else strcpy(decoded->mnemonic, "UNKNOWN");
            break;

        case OP_LOAD:
            decoded->type = 'I'; // Loads use the I-type encoding format 
            decoded->imm = SIGN_EXTEND(EXTRACT_BITS(inst, 31, 20), 12);
            if      (decoded->funct3 == 0x0) strcpy(decoded->mnemonic, "lb");
            else if (decoded->funct3 == 0x1) strcpy(decoded->mnemonic, "lh");
            else if (decoded->funct3 == 0x2) strcpy(decoded->mnemonic, "lw");
            else if (decoded->funct3 == 0x4) strcpy(decoded->mnemonic, "lbu");
            else if (decoded->funct3 == 0x5) strcpy(decoded->mnemonic, "lhu");
            else strcpy(decoded->mnemonic, "UNKNOWN");
            break;

        case OP_STORE:
            decoded->type = 'S';
            // S-type imm: inst[31:25] concatenated with inst[11:7]
            decoded->imm = SIGN_EXTEND((EXTRACT_BITS(inst, 31, 25) << 5) | EXTRACT_BITS(inst, 11, 7), 12);
            if      (decoded->funct3 == 0x0) strcpy(decoded->mnemonic, "sb");
            else if (decoded->funct3 == 0x1) strcpy(decoded->mnemonic, "sh");
            else if (decoded->funct3 == 0x2) strcpy(decoded->mnemonic, "sw");
            else strcpy(decoded->mnemonic, "UNKNOWN");
            break;

       

        
          

        default:
            decoded->type = 'X';
            strcpy(decoded->mnemonic, "UNKNOWN");
            break;

    }
}

void print_assembly(uint32_t addr, uint32_t raw_inst, const decoded_instr_t *decoded) {
    if (decoded->type == 'X' || strcmp(decoded->mnemonic, "UNKNOWN") == 0) {
        printf("0x%08X:\t%08X\tUNKNOWN\n", addr, raw_inst); 
        return;
    }

    printf("0x%08X:\t%08X\t%-8s\t", addr, raw_inst, decoded->mnemonic);
    
   switch(decoded->type) {
        case 'R': 
            // Format: mnemonic rd, rs1, rs2
            printf("x%u, x%u, x%u\n", decoded->rd, decoded->rs1, decoded->rs2); 
            break;
            
        case 'I': 
            if (decoded->opcode == OP_LOAD || decoded->opcode == OP_JALR) {
                // Format: mnemonic rd, imm(rs1)
                printf("x%u, %d(x%u)\n", decoded->rd, decoded->imm, decoded->rs1);
            } else {
                // Format: mnemonic rd, rs1, imm
                printf("x%u, x%u, %d\n", decoded->rd, decoded->rs1, decoded->imm); 
            }
            break;
            
        case 'S': 
            // Format: mnemonic rs2, imm(rs1)
            printf("x%u, %d(x%u)\n", decoded->rs2, decoded->imm, decoded->rs1); 
            break;
            
        case 'B': 
            // Format: mnemonic rs1, rs2, imm
            printf("x%u, x%u, %d\n", decoded->rs1, decoded->rs2, decoded->imm); 
            break;
            
        case 'U': 
        case 'J': 
            // Format: mnemonic rd, imm
            printf("x%u, %d\n", decoded->rd, decoded->imm); 
            break;
            
        default: 
            printf("\n"); 
            break;
    }
}