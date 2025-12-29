#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../include/arch/x86_instructions.h"

// Comprehensive x86 instruction table
static const instruction_def_t x86_instructions[] = {
    // Data Movement Instructions
    {0x88, 0xFF, "mov", "Eb,Gb", 2, 2},      // MOV r/m8, r8
    {0x89, 0xFF, "mov", "Ev,Gv", 2, 2},      // MOV r/m16/32, r16/32
    {0x8A, 0xFF, "mov", "Gb,Eb", 2, 2},      // MOV r8, r/m8
    {0x8B, 0xFF, "mov", "Gv,Ev", 2, 2},      // MOV r16/32, r/m16/32
    {0xB0, 0xF8, "mov", "AL,Ib", 2, 2},      // MOV AL, imm8
    {0xB1, 0xF8, "mov", "CL,Ib", 2, 2},      // MOV CL, imm8
    {0xB2, 0xF8, "mov", "DL,Ib", 2, 2},      // MOV DL, imm8
    {0xB3, 0xF8, "mov", "BL,Ib", 2, 2},      // MOV BL, imm8
    {0xB4, 0xF8, "mov", "AH,Ib", 2, 2},      // MOV AH, imm8
    {0xB5, 0xF8, "mov", "CH,Ib", 2, 2},      // MOV CH, imm8
    {0xB6, 0xF8, "mov", "DH,Ib", 2, 2},      // MOV DH, imm8
    {0xB7, 0xF8, "mov", "BH,Ib", 2, 2},      // MOV BH, imm8
    {0xB8, 0xF8, "mov", "eAX,Iv", 3, 2},     // MOV EAX, imm16/32
    {0xB9, 0xF8, "mov", "eCX,Iv", 3, 2},     // MOV ECX, imm16/32
    {0xBA, 0xF8, "mov", "eDX,Iv", 3, 2},     // MOV EDX, imm16/32
    {0xBB, 0xF8, "mov", "eBX,Iv", 3, 2},     // MOV EBX, imm16/32
    {0xBC, 0xF8, "mov", "eSP,Iv", 3, 2},     // MOV ESP, imm16/32
    {0xBD, 0xF8, "mov", "eBP,Iv", 3, 2},     // MOV EBP, imm16/32
    {0xBE, 0xF8, "mov", "eSI,Iv", 3, 2},     // MOV ESI, imm16/32
    {0xBF, 0xF8, "mov", "eDI,Iv", 3, 2},     // MOV EDI, imm16/32
    
    // Arithmetic Instructions
    {0x00, 0xFF, "add", "Eb,Gb", 2, 2},      // ADD r/m8, r8
    {0x01, 0xFF, "add", "Ev,Gv", 2, 2},      // ADD r/m16/32, r16/32
    {0x02, 0xFF, "add", "Gb,Eb", 2, 2},      // ADD r8, r/m8
    {0x03, 0xFF, "add", "Gv,Ev", 2, 2},      // ADD r16/32, r/m16/32
    {0x04, 0xFF, "add", "AL,Ib", 2, 2},      // ADD AL, imm8
    {0x05, 0xFF, "add", "eAX,Iv", 3, 2},     // ADD EAX, imm16/32
    
    {0x28, 0xFF, "sub", "Eb,Gb", 2, 2},      // SUB r/m8, r8
    {0x29, 0xFF, "sub", "Ev,Gv", 2, 2},      // SUB r/m16/32, r16/32
    {0x2A, 0xFF, "sub", "Gb,Eb", 2, 2},      // SUB r8, r/m8
    {0x2B, 0xFF, "sub", "Gv,Ev", 2, 2},      // SUB r16/32, r/m16/32
    {0x2C, 0xFF, "sub", "AL,Ib", 2, 2},      // SUB AL, imm8
    {0x2D, 0xFF, "sub", "eAX,Iv", 3, 2},     // SUB EAX, imm16/32
    
    {0x38, 0xFF, "cmp", "Eb,Gb", 2, 2},      // CMP r/m8, r8
    {0x39, 0xFF, "cmp", "Ev,Gv", 2, 2},      // CMP r/m16/32, r16/32
    {0x3A, 0xFF, "cmp", "Gb,Eb", 2, 2},      // CMP r8, r/m8
    {0x3B, 0xFF, "cmp", "Gv,Ev", 2, 2},      // CMP r16/32, r/m16/32
    {0x3C, 0xFF, "cmp", "AL,Ib", 2, 2},      // CMP AL, imm8
    {0x3D, 0xFF, "cmp", "eAX,Iv", 3, 2},     // CMP EAX, imm16/32
    
    // Logical Instructions
    {0x20, 0xFF, "and", "Eb,Gb", 2, 2},      // AND r/m8, r8
    {0x21, 0xFF, "and", "Ev,Gv", 2, 2},      // AND r/m16/32, r16/32
    {0x22, 0xFF, "and", "Gb,Eb", 2, 2},      // AND r8, r/m8
    {0x23, 0xFF, "and", "Gv,Ev", 2, 2},      // AND r16/32, r/m16/32
    {0x24, 0xFF, "and", "AL,Ib", 2, 2},      // AND AL, imm8
    {0x25, 0xFF, "and", "eAX,Iv", 3, 2},     // AND EAX, imm16/32
    
    {0x08, 0xFF, "or", "Eb,Gb", 2, 2},       // OR r/m8, r8
    {0x09, 0xFF, "or", "Ev,Gv", 2, 2},       // OR r/m16/32, r16/32
    {0x0A, 0xFF, "or", "Gb,Eb", 2, 2},       // OR r8, r/m8
    {0x0B, 0xFF, "or", "Gv,Ev", 2, 2},       // OR r16/32, r/m16/32
    {0x0C, 0xFF, "or", "AL,Ib", 2, 2},       // OR AL, imm8
    {0x0D, 0xFF, "or", "eAX,Iv", 3, 2},      // OR EAX, imm16/32
    
    {0x30, 0xFF, "xor", "Eb,Gb", 2, 2},      // XOR r/m8, r8
    {0x31, 0xFF, "xor", "Ev,Gv", 2, 2},      // XOR r/m16/32, r16/32
    {0x32, 0xFF, "xor", "Gb,Eb", 2, 2},      // XOR r8, r/m8
    {0x33, 0xFF, "xor", "Gv,Ev", 2, 2},      // XOR r16/32, r/m16/32
    {0x34, 0xFF, "xor", "AL,Ib", 2, 2},      // XOR AL, imm8
    {0x35, 0xFF, "xor", "eAX,Iv", 3, 2},     // XOR EAX, imm16/32
    
    // Control Flow Instructions
    {0xE8, 0xFF, "call", "Jv", 5, 1},        // CALL rel16/32
    {0xE9, 0xFF, "jmp", "Jv", 5, 1},         // JMP rel16/32
    {0xEB, 0xFF, "jmp", "Jb", 2, 1},         // JMP rel8
    {0xC3, 0xFF, "ret", "", 1, 0},           // RET
    {0xC2, 0xFF, "ret", "Iw", 3, 1},         // RET imm16
    
    // Conditional Jumps
    {0x70, 0xFF, "jo", "Jb", 2, 1},          // JO rel8
    {0x71, 0xFF, "jno", "Jb", 2, 1},         // JNO rel8
    {0x72, 0xFF, "jb", "Jb", 2, 1},          // JB/JNAE/JC rel8
    {0x73, 0xFF, "jnb", "Jb", 2, 1},         // JNB/JAE/JNC rel8
    {0x74, 0xFF, "jz", "Jb", 2, 1},          // JZ/JE rel8
    {0x75, 0xFF, "jnz", "Jb", 2, 1},         // JNZ/JNE rel8
    {0x76, 0xFF, "jbe", "Jb", 2, 1},         // JBE/JNA rel8
    {0x77, 0xFF, "ja", "Jb", 2, 1},          // JA/JNBE rel8
    {0x78, 0xFF, "js", "Jb", 2, 1},          // JS rel8
    {0x79, 0xFF, "jns", "Jb", 2, 1},         // JNS rel8
    {0x7A, 0xFF, "jp", "Jb", 2, 1},          // JP/JPE rel8
    {0x7B, 0xFF, "jnp", "Jb", 2, 1},         // JNP/JPO rel8
    {0x7C, 0xFF, "jl", "Jb", 2, 1},          // JL/JNGE rel8
    {0x7D, 0xFF, "jge", "Jb", 2, 1},         // JGE/JNL rel8
    {0x7E, 0xFF, "jle", "Jb", 2, 1},         // JLE/JNG rel8
    {0x7F, 0xFF, "jg", "Jb", 2, 1},          // JG/JNLE rel8
    
    // Stack Operations
    {0x50, 0xF8, "push", "eAX", 1, 1},       // PUSH EAX
    {0x51, 0xF8, "push", "eCX", 1, 1},       // PUSH ECX
    {0x52, 0xF8, "push", "eDX", 1, 1},       // PUSH EDX
    {0x53, 0xF8, "push", "eBX", 1, 1},       // PUSH EBX
    {0x54, 0xF8, "push", "eSP", 1, 1},       // PUSH ESP
    {0x55, 0xF8, "push", "eBP", 1, 1},       // PUSH EBP
    {0x56, 0xF8, "push", "eSI", 1, 1},       // PUSH ESI
    {0x57, 0xF8, "push", "eDI", 1, 1},       // PUSH EDI
    
    {0x58, 0xF8, "pop", "eAX", 1, 1},        // POP EAX
    {0x59, 0xF8, "pop", "eCX", 1, 1},        // POP ECX
    {0x5A, 0xF8, "pop", "eDX", 1, 1},        // POP EDX
    {0x5B, 0xF8, "pop", "eBX", 1, 1},        // POP EBX
    {0x5C, 0xF8, "pop", "eSP", 1, 1},        // POP ESP
    {0x5D, 0xF8, "pop", "eBP", 1, 1},        // POP EBP
    {0x5E, 0xF8, "pop", "eSI", 1, 1},        // POP ESI
    {0x5F, 0xF8, "pop", "eDI", 1, 1},        // POP EDI
    
    // Miscellaneous
    {0x90, 0xFF, "nop", "", 1, 0},           // NOP
    {0xCC, 0xFF, "int3", "", 1, 0},          // INT 3
    {0xCD, 0xFF, "int", "Ib", 2, 1},         // INT imm8
    {0xF4, 0xFF, "hlt", "", 1, 0},           // HLT
    {0xCB, 0xFF, "retf", "", 1, 0},          // RETF
    {0xCA, 0xFF, "retf", "Iw", 3, 1},        // RETF imm16
    
    // String Operations
    {0xA4, 0xFF, "movsb", "", 1, 0},         // MOVSB
    {0xA5, 0xFF, "movs", "", 1, 0},          // MOVS
    {0xA6, 0xFF, "cmpsb", "", 1, 0},         // CMPSB
    {0xA7, 0xFF, "cmps", "", 1, 0},          // CMPS
    {0xAA, 0xFF, "stosb", "", 1, 0},         // STOSB
    {0xAB, 0xFF, "stos", "", 1, 0},          // STOS
    {0xAC, 0xFF, "lodsb", "", 1, 0},         // LODSB
    {0xAD, 0xFF, "lods", "", 1, 0},          // LODS
    {0xAE, 0xFF, "scasb", "", 1, 0},         // SCASB
    {0xAF, 0xFF, "scas", "", 1, 0},          // SCAS
    
    // Increment/Decrement
    {0x40, 0xF8, "inc", "eAX", 1, 1},        // INC EAX
    {0x41, 0xF8, "inc", "eCX", 1, 1},        // INC ECX
    {0x42, 0xF8, "inc", "eDX", 1, 1},        // INC EDX
    {0x43, 0xF8, "inc", "eBX", 1, 1},        // INC EBX
    {0x44, 0xF8, "inc", "eSP", 1, 1},        // INC ESP
    {0x45, 0xF8, "inc", "eBP", 1, 1},        // INC EBP
    {0x46, 0xF8, "inc", "eSI", 1, 1},        // INC ESI
    {0x47, 0xF8, "inc", "eDI", 1, 1},        // INC EDI
    
    {0x48, 0xF8, "dec", "eAX", 1, 1},        // DEC EAX
    {0x49, 0xF8, "dec", "eCX", 1, 1},        // DEC ECX
    {0x4A, 0xF8, "dec", "eDX", 1, 1},        // DEC EDX
    {0x4B, 0xF8, "dec", "eBX", 1, 1},        // DEC EBX
    {0x4C, 0xF8, "dec", "eSP", 1, 1},        // DEC ESP
    {0x4D, 0xF8, "dec", "eBP", 1, 1},        // DEC EBP
    {0x4E, 0xF8, "dec", "eSI", 1, 1},        // DEC ESI
    {0x4F, 0xF8, "dec", "eDI", 1, 1},        // DEC EDI
    
    {0x00, 0x00, NULL, NULL, 0, 0}           // Sentinel
};

// Register name tables
static const char* reg8_names[] = {
    "al", "cl", "dl", "bl", "ah", "ch", "dh", "bh"
};

static const char* reg16_names[] = {
    "ax", "cx", "dx", "bx", "sp", "bp", "si", "di"
};

static const char* reg32_names[] = {
    "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"
};

modrm_t parse_modrm(uint8_t byte) {
    modrm_t modrm;
    modrm.mod = (byte >> 6) & 0x3;
    modrm.reg = (byte >> 3) & 0x7;
    modrm.rm = byte & 0x7;
    return modrm;
}

sib_t parse_sib(uint8_t byte) {
    sib_t sib;
    sib.scale = (byte >> 6) & 0x3;
    sib.index = (byte >> 3) & 0x7;
    sib.base = byte & 0x7;
    return sib;
}

const char* x86_get_register_name(int reg_num) {
    if (reg_num >= 0 && reg_num < 8) {
        return reg32_names[reg_num];
    }
    return "unknown";
}

static const instruction_def_t* find_instruction(uint8_t opcode) {
    for (int i = 0; x86_instructions[i].mnemonic != NULL; i++) {
        if ((opcode & x86_instructions[i].mask) == (x86_instructions[i].opcode & x86_instructions[i].mask)) {
            return &x86_instructions[i];
        }
    }
    return NULL;
}

int decode_modrm_operand(uint8_t *bytes, size_t max_bytes, int *offset, modrm_t modrm, 
                        bool is_16bit, operand_t *operand) {
    // Simplified ModR/M decoding - full implementation would handle all addressing modes
    if (modrm.mod == 3) {
        // Register addressing
        operand->type = OP_REG;
        operand->value = modrm.rm;
        operand->size = is_16bit ? 2 : 4;
        return 0;
    } else {
        // Memory addressing - simplified
        operand->type = OP_MEM;
        operand->value = 0;
        operand->size = is_16bit ? 2 : 4;
        
        if (modrm.mod == 1) {
            // 8-bit displacement
            if (*offset < (int)max_bytes) {
                operand->value = bytes[*offset];
                (*offset)++;
                return 1;
            }
        } else if (modrm.mod == 2) {
            // 32-bit displacement
            if (*offset + 3 < (int)max_bytes) {
                operand->value = bytes[*offset] | (bytes[*offset + 1] << 8) |
                               (bytes[*offset + 2] << 16) | (bytes[*offset + 3] << 24);
                *offset += 4;
                return 4;
            }
        }
    }
    return 0;
}

int x86_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr) {
    if (max_bytes == 0) return 0;
    
    uint8_t opcode = bytes[0];
    const instruction_def_t *def = find_instruction(opcode);
    
    if (!def) {
        // Unknown instruction
        instr->mnemonic = "db";
        instr->operand_count = 1;
        instr->operands[0].type = OP_IMM;
        instr->operands[0].value = opcode;
        instr->operands[0].size = 1;
        instr->length = 1;
        instr->address = address;
        return 1;
    }
    
    instr->mnemonic = def->mnemonic;
    instr->address = address;
    instr->length = 1;
    instr->operand_count = 0;
    
    int offset = 1;
    
    // Handle immediate operands based on instruction format
    if (strstr(def->format, "Ib")) {
        // 8-bit immediate
        if (offset < (int)max_bytes) {
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = bytes[offset];
            instr->operands[instr->operand_count].size = 1;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Iv")) {
        // 16/32-bit immediate
        if (offset + 1 < (int)max_bytes) {
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = bytes[offset] | (bytes[offset + 1] << 8);
            instr->operands[instr->operand_count].size = 2;
            instr->operand_count++;
            offset += 2;
        }
    } else if (strstr(def->format, "Jb")) {
        // 8-bit relative jump
        if (offset < (int)max_bytes) {
            int8_t rel = (int8_t)bytes[offset];
            instr->operands[instr->operand_count].type = OP_REL;
            instr->operands[instr->operand_count].value = address + offset + 1 + rel;
            instr->operands[instr->operand_count].size = 1;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Jv")) {
        // 16/32-bit relative jump
        if (offset + 3 < (int)max_bytes) {
            int32_t rel = bytes[offset] | (bytes[offset + 1] << 8) |
                         (bytes[offset + 2] << 16) | (bytes[offset + 3] << 24);
            instr->operands[instr->operand_count].type = OP_REL;
            instr->operands[instr->operand_count].value = address + offset + 4 + rel;
            instr->operands[instr->operand_count].size = 4;
            instr->operand_count++;
            offset += 4;
        }
    }
    
    // Handle ModR/M byte if present
    if (strstr(def->format, "Eb") || strstr(def->format, "Ev") || 
        strstr(def->format, "Gb") || strstr(def->format, "Gv")) {
        if (offset < (int)max_bytes) {
            modrm_t modrm = parse_modrm(bytes[offset]);
            offset++;
            
            // Add register operand
            instr->operands[instr->operand_count].type = OP_REG;
            instr->operands[instr->operand_count].value = modrm.reg;
            instr->operands[instr->operand_count].size = strstr(def->format, "b") ? 1 : 4;
            instr->operand_count++;
            
            // Add r/m operand
            decode_modrm_operand(bytes, max_bytes, &offset, modrm, false, 
                                &instr->operands[instr->operand_count]);
            instr->operand_count++;
        }
    }
    
    instr->length = offset;
    return offset;
}

void x86_print_instruction(const decoded_instruction_t *instr) {
    printf("%s", instr->mnemonic);
    
    for (int i = 0; i < instr->operand_count; i++) {
        if (i == 0) printf(" ");
        else printf(", ");
        
        switch (instr->operands[i].type) {
            case OP_REG:
                if (instr->operands[i].size == 1) {
                    printf("%s", reg8_names[instr->operands[i].value & 7]);
                } else if (instr->operands[i].size == 2) {
                    printf("%s", reg16_names[instr->operands[i].value & 7]);
                } else {
                    printf("%s", reg32_names[instr->operands[i].value & 7]);
                }
                break;
            case OP_IMM:
                if (instr->operands[i].size == 1) {
                    printf("0x%02X", instr->operands[i].value);
                } else if (instr->operands[i].size == 2) {
                    printf("0x%04X", instr->operands[i].value);
                } else {
                    printf("0x%08X", instr->operands[i].value);
                }
                break;
            case OP_REL:
                printf("0x%08lX", (unsigned long)instr->operands[i].value);
                break;
            case OP_MEM:
                printf("[0x%08X]", instr->operands[i].value);
                break;
            default:
                printf("?");
                break;
        }
    }
}

int x86_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output) {
    // Simplified assembler - would need full parser for complete implementation
    if (!instruction || !output || max_output == 0) return -1;
    
    // Handle simple cases for now
    if (strcmp(instruction, "nop") == 0) {
        output[0] = 0x90;
        return 1;
    } else if (strcmp(instruction, "ret") == 0) {
        output[0] = 0xC3;
        return 1;
    } else if (strncmp(instruction, "int ", 4) == 0) {
        if (max_output >= 2) {
            output[0] = 0xCD;
            output[1] = (uint8_t)strtoul(instruction + 4, NULL, 0);
            return 2;
        }
    }
    
    return -1; // Not implemented
}

// Architecture interface
const arch_interface_t x86_interface = {
    .disassemble = x86_disassemble,
    .assemble = x86_assemble,
    .print_instruction = x86_print_instruction,
    .get_register_name = x86_get_register_name
};
