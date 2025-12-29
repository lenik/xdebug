#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../include/arch/x86_64_instructions.h"

// x86_64 register name tables
static const char* reg64_names[] = {
    "rax", "rcx", "rdx", "rbx", "rsp", "rbp", "rsi", "rdi",
    "r8", "r9", "r10", "r11", "r12", "r13", "r14", "r15"
};

static const char* reg32_names[] = {
    "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi",
    "r8d", "r9d", "r10d", "r11d", "r12d", "r13d", "r14d", "r15d"
};

static const char* reg16_names[] = {
    "ax", "cx", "dx", "bx", "sp", "bp", "si", "di",
    "r8w", "r9w", "r10w", "r11w", "r12w", "r13w", "r14w", "r15w"
};

static const char* reg8_names[] = {
    "al", "cl", "dl", "bl", "ah", "ch", "dh", "bh",
    "r8b", "r9b", "r10b", "r11b", "r12b", "r13b", "r14b", "r15b"
};

const char* x86_64_get_register_name(int reg_num) {
    if (reg_num >= 0 && reg_num < 16) {
        return reg64_names[reg_num];
    }
    return "unknown";
}

rex_prefix_t parse_rex_prefix(uint8_t byte) {
    rex_prefix_t rex;
    rex.present = (byte & 0xF0) == 0x40;
    rex.w = (byte & 0x08) != 0;
    rex.r = (byte & 0x04) != 0;
    rex.x = (byte & 0x02) != 0;
    rex.b = (byte & 0x01) != 0;
    return rex;
}

// Extended x86_64 instruction table (includes x86 + x86_64 specific)
static const instruction_def_t x86_64_instructions[] = {
    // 64-bit specific MOV instructions
    {0x48, 0xFF, "mov", "rax,imm64", 9, 2},   // MOV RAX, imm64 (with REX.W)
    {0x49, 0xFF, "mov", "rcx,imm64", 9, 2},   // MOV RCX, imm64 (with REX.W)
    
    // Include all x86 instructions plus 64-bit extensions
    {0x88, 0xFF, "mov", "Eb,Gb", 2, 2},      // MOV r/m8, r8
    {0x89, 0xFF, "mov", "Ev,Gv", 2, 2},      // MOV r/m16/32/64, r16/32/64
    {0x8A, 0xFF, "mov", "Gb,Eb", 2, 2},      // MOV r8, r/m8
    {0x8B, 0xFF, "mov", "Gv,Ev", 2, 2},      // MOV r16/32/64, r/m16/32/64
    
    // 64-bit arithmetic
    {0x00, 0xFF, "add", "Eb,Gb", 2, 2},      // ADD r/m8, r8
    {0x01, 0xFF, "add", "Ev,Gv", 2, 2},      // ADD r/m16/32/64, r16/32/64
    {0x02, 0xFF, "add", "Gb,Eb", 2, 2},      // ADD r8, r/m8
    {0x03, 0xFF, "add", "Gv,Ev", 2, 2},      // ADD r16/32/64, r/m16/32/64
    {0x04, 0xFF, "add", "AL,Ib", 2, 2},      // ADD AL, imm8
    {0x05, 0xFF, "add", "rAX,Iz", 5, 2},     // ADD RAX, imm32
    
    {0x28, 0xFF, "sub", "Eb,Gb", 2, 2},      // SUB r/m8, r8
    {0x29, 0xFF, "sub", "Ev,Gv", 2, 2},      // SUB r/m16/32/64, r16/32/64
    {0x2A, 0xFF, "sub", "Gb,Eb", 2, 2},      // SUB r8, r/m8
    {0x2B, 0xFF, "sub", "Gv,Ev", 2, 2},      // SUB r16/32/64, r/m16/32/64
    {0x2C, 0xFF, "sub", "AL,Ib", 2, 2},      // SUB AL, imm8
    {0x2D, 0xFF, "sub", "rAX,Iz", 5, 2},     // SUB RAX, imm32
    
    // 64-bit stack operations
    {0x50, 0xF8, "push", "rAX", 1, 1},       // PUSH RAX
    {0x51, 0xF8, "push", "rCX", 1, 1},       // PUSH RCX
    {0x52, 0xF8, "push", "rDX", 1, 1},       // PUSH RDX
    {0x53, 0xF8, "push", "rBX", 1, 1},       // PUSH RBX
    {0x54, 0xF8, "push", "rSP", 1, 1},       // PUSH RSP
    {0x55, 0xF8, "push", "rBP", 1, 1},       // PUSH RBP
    {0x56, 0xF8, "push", "rSI", 1, 1},       // PUSH RSI
    {0x57, 0xF8, "push", "rDI", 1, 1},       // PUSH RDI
    
    {0x58, 0xF8, "pop", "rAX", 1, 1},        // POP RAX
    {0x59, 0xF8, "pop", "rCX", 1, 1},        // POP RCX
    {0x5A, 0xF8, "pop", "rDX", 1, 1},        // POP RDX
    {0x5B, 0xF8, "pop", "rBX", 1, 1},        // POP RBX
    {0x5C, 0xF8, "pop", "rSP", 1, 1},        // POP RSP
    {0x5D, 0xF8, "pop", "rBP", 1, 1},        // POP RBP
    {0x5E, 0xF8, "pop", "rSI", 1, 1},        // POP RSI
    {0x5F, 0xF8, "pop", "rDI", 1, 1},        // POP RDI
    
    // Control flow (same as x86 but with 64-bit addresses)
    {0xE8, 0xFF, "call", "Jz", 5, 1},        // CALL rel32
    {0xE9, 0xFF, "jmp", "Jz", 5, 1},         // JMP rel32
    {0xEB, 0xFF, "jmp", "Jb", 2, 1},         // JMP rel8
    {0xC3, 0xFF, "ret", "", 1, 0},           // RET
    
    // Conditional jumps (same opcodes as x86)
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
    
    // Miscellaneous
    {0x90, 0xFF, "nop", "", 1, 0},           // NOP
    {0xCC, 0xFF, "int3", "", 1, 0},          // INT 3
    {0xCD, 0xFF, "int", "Ib", 2, 1},         // INT imm8
    {0xF4, 0xFF, "hlt", "", 1, 0},           // HLT
    
    {0x00, 0x00, NULL, NULL, 0, 0}           // Sentinel
};

static const instruction_def_t* find_x86_64_instruction(uint8_t opcode) {
    for (int i = 0; x86_64_instructions[i].mnemonic != NULL; i++) {
        if ((opcode & x86_64_instructions[i].mask) == (x86_64_instructions[i].opcode & x86_64_instructions[i].mask)) {
            return &x86_64_instructions[i];
        }
    }
    return NULL;
}

int x86_64_decode_with_rex(uint8_t *bytes, size_t max_bytes, uint64_t address, 
                          rex_prefix_t rex, decoded_instruction_t *instr) {
    if (max_bytes == 0) return 0;
    
    uint8_t opcode = bytes[0];
    const instruction_def_t *def = find_x86_64_instruction(opcode);
    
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
    bool is_64bit = rex.w;
    
    // Handle immediate operands
    if (strstr(def->format, "Ib")) {
        // 8-bit immediate
        if (offset < (int)max_bytes) {
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = bytes[offset];
            instr->operands[instr->operand_count].size = 1;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Iz")) {
        // 32-bit immediate (sign-extended to 64-bit in 64-bit mode)
        if (offset + 3 < (int)max_bytes) {
            uint32_t imm32 = bytes[offset] | (bytes[offset + 1] << 8) |
                            (bytes[offset + 2] << 16) | (bytes[offset + 3] << 24);
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = imm32;
            instr->operands[instr->operand_count].size = is_64bit ? 8 : 4;
            instr->operand_count++;
            offset += 4;
        }
    } else if (strstr(def->format, "Jb")) {
        // 8-bit relative jump
        if (offset < (int)max_bytes) {
            int8_t rel = (int8_t)bytes[offset];
            instr->operands[instr->operand_count].type = OP_REL;
            instr->operands[instr->operand_count].value = address + offset + 1 + rel;
            instr->operands[instr->operand_count].size = 8;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Jz")) {
        // 32-bit relative jump
        if (offset + 3 < (int)max_bytes) {
            int32_t rel = bytes[offset] | (bytes[offset + 1] << 8) |
                         (bytes[offset + 2] << 16) | (bytes[offset + 3] << 24);
            instr->operands[instr->operand_count].type = OP_REL;
            instr->operands[instr->operand_count].value = address + offset + 4 + rel;
            instr->operands[instr->operand_count].size = 8;
            instr->operand_count++;
            offset += 4;
        }
    }
    
    // Handle register operands encoded in opcode
    if (strstr(def->format, "rAX") || strstr(def->format, "rCX") || 
        strstr(def->format, "rDX") || strstr(def->format, "rBX") ||
        strstr(def->format, "rSP") || strstr(def->format, "rBP") ||
        strstr(def->format, "rSI") || strstr(def->format, "rDI")) {
        
        int reg_num = opcode & 0x7;
        if (rex.b) reg_num += 8; // REX.B extends the register field
        
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = reg_num;
        instr->operands[instr->operand_count].size = is_64bit ? 8 : 4;
        instr->operand_count++;
    }
    
    instr->length = offset;
    return offset;
}

int x86_64_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr) {
    if (max_bytes == 0) return 0;
    
    int offset = 0;
    rex_prefix_t rex = {false, false, false, false, false};
    
    // Check for REX prefix
    if ((bytes[offset] & 0xF0) == 0x40) {
        rex = parse_rex_prefix(bytes[offset]);
        offset++;
        if (offset >= (int)max_bytes) return 0;
    }
    
    return x86_64_decode_with_rex(bytes + offset, max_bytes - offset, address, rex, instr) + offset;
}

void x86_64_print_instruction(const decoded_instruction_t *instr) {
    printf("%s", instr->mnemonic);
    
    for (int i = 0; i < instr->operand_count; i++) {
        if (i == 0) printf(" ");
        else printf(", ");
        
        switch (instr->operands[i].type) {
            case OP_REG:
                if (instr->operands[i].size == 1) {
                    printf("%s", reg8_names[instr->operands[i].value & 15]);
                } else if (instr->operands[i].size == 2) {
                    printf("%s", reg16_names[instr->operands[i].value & 15]);
                } else if (instr->operands[i].size == 4) {
                    printf("%s", reg32_names[instr->operands[i].value & 15]);
                } else {
                    printf("%s", reg64_names[instr->operands[i].value & 15]);
                }
                break;
            case OP_IMM:
                if (instr->operands[i].size == 1) {
                    printf("0x%02X", instr->operands[i].value);
                } else if (instr->operands[i].size == 2) {
                    printf("0x%04X", instr->operands[i].value);
                } else if (instr->operands[i].size == 4) {
                    printf("0x%08X", instr->operands[i].value);
                } else {
                    printf("0x%016lX", (unsigned long)instr->operands[i].value);
                }
                break;
            case OP_REL:
                printf("0x%016lX", (unsigned long)instr->operands[i].value);
                break;
            case OP_MEM:
                printf("[0x%016lX]", (unsigned long)instr->operands[i].value);
                break;
            default:
                printf("?");
                break;
        }
    }
}

int x86_64_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output) {
    // Simplified assembler for x86_64
    if (!instruction || !output || max_output == 0) return -1;
    
    // Handle simple cases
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
const arch_interface_t x86_64_interface = {
    .disassemble = x86_64_disassemble,
    .assemble = x86_64_assemble,
    .print_instruction = x86_64_print_instruction,
    .get_register_name = x86_64_get_register_name
};
