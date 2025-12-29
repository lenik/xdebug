#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../include/arch/x86_real_instructions.h"

// x86 Real Mode register names
static const char* reg16_names[] = {
    "ax", "cx", "dx", "bx", "sp", "bp", "si", "di"
};

static const char* reg8_names[] = {
    "al", "cl", "dl", "bl", "ah", "ch", "dh", "bh"
};

static const char* seg_names[] = {
    "es", "cs", "ss", "ds"
};

// Real mode instruction table (16-bit focused)
static const instruction_def_t x86_real_instructions[] = {
    // Data Movement Instructions (16-bit default)
    {0x88, 0xFF, "mov", "Eb,Gb", 2, 2},      // MOV r/m8, r8
    {0x89, 0xFF, "mov", "Ew,Gw", 2, 2},      // MOV r/m16, r16
    {0x8A, 0xFF, "mov", "Gb,Eb", 2, 2},      // MOV r8, r/m8
    {0x8B, 0xFF, "mov", "Gw,Ew", 2, 2},      // MOV r16, r/m16
    {0xB0, 0xF8, "mov", "AL,Ib", 2, 2},      // MOV AL, imm8
    {0xB1, 0xF8, "mov", "CL,Ib", 2, 2},      // MOV CL, imm8
    {0xB2, 0xF8, "mov", "DL,Ib", 2, 2},      // MOV DL, imm8
    {0xB3, 0xF8, "mov", "BL,Ib", 2, 2},      // MOV BL, imm8
    {0xB4, 0xF8, "mov", "AH,Ib", 2, 2},      // MOV AH, imm8
    {0xB5, 0xF8, "mov", "CH,Ib", 2, 2},      // MOV CH, imm8
    {0xB6, 0xF8, "mov", "DH,Ib", 2, 2},      // MOV DH, imm8
    {0xB7, 0xF8, "mov", "BH,Ib", 2, 2},      // MOV BH, imm8
    {0xB8, 0xF8, "mov", "AX,Iw", 3, 2},      // MOV AX, imm16
    {0xB9, 0xF8, "mov", "CX,Iw", 3, 2},      // MOV CX, imm16
    {0xBA, 0xF8, "mov", "DX,Iw", 3, 2},      // MOV DX, imm16
    {0xBB, 0xF8, "mov", "BX,Iw", 3, 2},      // MOV BX, imm16
    {0xBC, 0xF8, "mov", "SP,Iw", 3, 2},      // MOV SP, imm16
    {0xBD, 0xF8, "mov", "BP,Iw", 3, 2},      // MOV BP, imm16
    {0xBE, 0xF8, "mov", "SI,Iw", 3, 2},      // MOV SI, imm16
    {0xBF, 0xF8, "mov", "DI,Iw", 3, 2},      // MOV DI, imm16
    
    // Arithmetic Instructions (16-bit)
    {0x00, 0xFF, "add", "Eb,Gb", 2, 2},      // ADD r/m8, r8
    {0x01, 0xFF, "add", "Ew,Gw", 2, 2},      // ADD r/m16, r16
    {0x02, 0xFF, "add", "Gb,Eb", 2, 2},      // ADD r8, r/m8
    {0x03, 0xFF, "add", "Gw,Ew", 2, 2},      // ADD r16, r/m16
    {0x04, 0xFF, "add", "AL,Ib", 2, 2},      // ADD AL, imm8
    {0x05, 0xFF, "add", "AX,Iw", 3, 2},      // ADD AX, imm16
    
    // SUB Instructions
    {0x28, 0xFF, "sub", "Eb,Gb", 2, 2},      // SUB r/m8, r8
    {0x29, 0xFF, "sub", "Ew,Gw", 2, 2},      // SUB r/m16, r16
    {0x2A, 0xFF, "sub", "Gb,Eb", 2, 2},      // SUB r8, r/m8
    {0x2B, 0xFF, "sub", "Gw,Ew", 2, 2},      // SUB r16, r/m16
    {0x2C, 0xFF, "sub", "AL,Ib", 2, 2},      // SUB AL, imm8
    {0x2D, 0xFF, "sub", "AX,Iw", 3, 2},      // SUB AX, imm16
    
    // CMP Instructions
    {0x38, 0xFF, "cmp", "Eb,Gb", 2, 2},      // CMP r/m8, r8
    {0x39, 0xFF, "cmp", "Ew,Gw", 2, 2},      // CMP r/m16, r16
    {0x3A, 0xFF, "cmp", "Gb,Eb", 2, 2},      // CMP r8, r/m8
    {0x3B, 0xFF, "cmp", "Gw,Ew", 2, 2},      // CMP r16, r/m16
    {0x3C, 0xFF, "cmp", "AL,Ib", 2, 2},      // CMP AL, imm8
    {0x3D, 0xFF, "cmp", "AX,Iw", 3, 2},      // CMP AX, imm16
    
    // AND Instructions
    {0x20, 0xFF, "and", "Eb,Gb", 2, 2},      // AND r/m8, r8
    {0x21, 0xFF, "and", "Ew,Gw", 2, 2},      // AND r/m16, r16
    {0x22, 0xFF, "and", "Gb,Eb", 2, 2},      // AND r8, r/m8
    {0x23, 0xFF, "and", "Gw,Ew", 2, 2},      // AND r16, r/m16
    {0x24, 0xFF, "and", "AL,Ib", 2, 2},      // AND AL, imm8
    {0x25, 0xFF, "and", "AX,Iw", 3, 2},      // AND AX, imm16
    
    // OR Instructions
    {0x08, 0xFF, "or", "Eb,Gb", 2, 2},       // OR r/m8, r8
    {0x09, 0xFF, "or", "Ew,Gw", 2, 2},       // OR r/m16, r16
    {0x0A, 0xFF, "or", "Gb,Eb", 2, 2},       // OR r8, r/m8
    {0x0B, 0xFF, "or", "Gw,Ew", 2, 2},       // OR r16, r/m16
    {0x0C, 0xFF, "or", "AL,Ib", 2, 2},       // OR AL, imm8
    {0x0D, 0xFF, "or", "AX,Iw", 3, 2},       // OR AX, imm16
    
    // XOR Instructions
    {0x30, 0xFF, "xor", "Eb,Gb", 2, 2},      // XOR r/m8, r8
    {0x31, 0xFF, "xor", "Ew,Gw", 2, 2},      // XOR r/m16, r16
    {0x32, 0xFF, "xor", "Gb,Eb", 2, 2},      // XOR r8, r/m8
    {0x33, 0xFF, "xor", "Gw,Ew", 2, 2},      // XOR r16, r/m16
    {0x34, 0xFF, "xor", "AL,Ib", 2, 2},      // XOR AL, imm8
    {0x35, 0xFF, "xor", "AX,Iw", 3, 2},      // XOR AX, imm16
    
    // INC/DEC Instructions
    {0x40, 0xF8, "inc", "AX", 1, 1},         // INC AX
    {0x41, 0xF8, "inc", "CX", 1, 1},         // INC CX
    {0x42, 0xF8, "inc", "DX", 1, 1},         // INC DX
    {0x43, 0xF8, "inc", "BX", 1, 1},         // INC BX
    {0x44, 0xF8, "inc", "SP", 1, 1},         // INC SP
    {0x45, 0xF8, "inc", "BP", 1, 1},         // INC BP
    {0x46, 0xF8, "inc", "SI", 1, 1},         // INC SI
    {0x47, 0xF8, "inc", "DI", 1, 1},         // INC DI
    
    {0x48, 0xF8, "dec", "AX", 1, 1},         // DEC AX
    {0x49, 0xF8, "dec", "CX", 1, 1},         // DEC CX
    {0x4A, 0xF8, "dec", "DX", 1, 1},         // DEC DX
    {0x4B, 0xF8, "dec", "BX", 1, 1},         // DEC BX
    {0x4C, 0xF8, "dec", "SP", 1, 1},         // DEC SP
    {0x4D, 0xF8, "dec", "BP", 1, 1},         // DEC BP
    {0x4E, 0xF8, "dec", "SI", 1, 1},         // DEC SI
    {0x4F, 0xF8, "dec", "DI", 1, 1},         // DEC DI
    
    // Stack Operations (16-bit)
    {0x50, 0xF8, "push", "AX", 1, 1},        // PUSH AX
    {0x51, 0xF8, "push", "CX", 1, 1},        // PUSH CX
    {0x52, 0xF8, "push", "DX", 1, 1},        // PUSH DX
    {0x53, 0xF8, "push", "BX", 1, 1},        // PUSH BX
    {0x54, 0xF8, "push", "SP", 1, 1},        // PUSH SP
    {0x55, 0xF8, "push", "BP", 1, 1},        // PUSH BP
    {0x56, 0xF8, "push", "SI", 1, 1},        // PUSH SI
    {0x57, 0xF8, "push", "DI", 1, 1},        // PUSH DI
    
    {0x58, 0xF8, "pop", "AX", 1, 1},         // POP AX
    {0x59, 0xF8, "pop", "CX", 1, 1},         // POP CX
    {0x5A, 0xF8, "pop", "DX", 1, 1},         // POP DX
    {0x5B, 0xF8, "pop", "BX", 1, 1},         // POP BX
    {0x5C, 0xF8, "pop", "SP", 1, 1},         // POP SP
    {0x5D, 0xF8, "pop", "BP", 1, 1},         // POP BP
    {0x5E, 0xF8, "pop", "SI", 1, 1},         // POP SI
    {0x5F, 0xF8, "pop", "DI", 1, 1},         // POP DI
    
    // Control Flow (16-bit addresses)
    {0xE8, 0xFF, "call", "Jw", 3, 1},        // CALL rel16
    {0xE9, 0xFF, "jmp", "Jw", 3, 1},         // JMP rel16
    {0xEB, 0xFF, "jmp", "Jb", 2, 1},         // JMP rel8
    {0xC3, 0xFF, "ret", "", 1, 0},           // RET
    {0xC2, 0xFF, "ret", "Iw", 3, 1},         // RET imm16
    
    // Conditional Jumps (8-bit relative)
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
    
    // String Instructions
    {0xA4, 0xFF, "movsb", "", 1, 0},         // MOVSB
    {0xA5, 0xFF, "movsw", "", 1, 0},         // MOVSW
    {0xAA, 0xFF, "stosb", "", 1, 0},         // STOSB
    {0xAB, 0xFF, "stosw", "", 1, 0},         // STOSW
    {0xAC, 0xFF, "lodsb", "", 1, 0},         // LODSB
    {0xAD, 0xFF, "lodsw", "", 1, 0},         // LODSW
    {0xA6, 0xFF, "cmpsb", "", 1, 0},         // CMPSB
    {0xA7, 0xFF, "cmpsw", "", 1, 0},         // CMPSW
    
    // Shift/Rotate Instructions
    {0xD0, 0xFC, "rol", "Eb,1", 2, 2},       // ROL r/m8, 1
    {0xD1, 0xFC, "rol", "Ew,1", 2, 2},       // ROL r/m16, 1
    {0xD2, 0xFC, "rol", "Eb,CL", 2, 2},      // ROL r/m8, CL
    {0xD3, 0xFC, "rol", "Ew,CL", 2, 2},      // ROL r/m16, CL
    
    // Flag Instructions
    {0xF8, 0xFF, "clc", "", 1, 0},           // CLC
    {0xF9, 0xFF, "stc", "", 1, 0},           // STC
    {0xFA, 0xFF, "cli", "", 1, 0},           // CLI
    {0xFB, 0xFF, "sti", "", 1, 0},           // STI
    {0xFC, 0xFF, "cld", "", 1, 0},           // CLD
    {0xFD, 0xFF, "std", "", 1, 0},           // STD
    
    // Real mode specific instructions
    {0x90, 0xFF, "nop", "", 1, 0},           // NOP
    {0xCC, 0xFF, "int3", "", 1, 0},          // INT 3
    {0xCD, 0xFF, "int", "Ib", 2, 1},         // INT imm8
    {0xF4, 0xFF, "hlt", "", 1, 0},           // HLT
    {0xCF, 0xFF, "iret", "", 1, 0},          // IRET (16-bit)
    
    // I/O Instructions
    {0xE4, 0xFF, "in", "AL,Ib", 2, 2},       // IN AL, imm8
    {0xE5, 0xFF, "in", "AX,Ib", 2, 2},       // IN AX, imm8
    {0xE6, 0xFF, "out", "Ib,AL", 2, 2},      // OUT imm8, AL
    {0xE7, 0xFF, "out", "Ib,AX", 2, 2},      // OUT imm8, AX
    {0xEC, 0xFF, "in", "AL,DX", 1, 0},       // IN AL, DX
    {0xED, 0xFF, "in", "AX,DX", 1, 0},       // IN AX, DX
    {0xEE, 0xFF, "out", "DX,AL", 1, 0},      // OUT DX, AL
    {0xEF, 0xFF, "out", "DX,AX", 1, 0},      // OUT DX, AX
    
    // Memory addressing variants
    {0xA0, 0xFF, "mov", "AL,Ob", 3, 2},       // MOV AL, moffs8
    {0xA1, 0xFF, "mov", "AX,Ov", 3, 2},       // MOV AX, moffs16
    {0xA2, 0xFF, "mov", "Ob,AL", 3, 2},       // MOV moffs8, AL
    {0xA3, 0xFF, "mov", "Ov,AX", 3, 2},       // MOV moffs16, AX
    
    // Shift and rotate instructions
    {0xD0, 0xFE, "rol", "Eb,1", 2, 2},        // ROL r/m8, 1
    {0xD1, 0xFE, "rol", "Ev,1", 2, 2},        // ROL r/m16, 1
    {0xD2, 0xFE, "rol", "Eb,CL", 2, 2},       // ROL r/m8, CL
    {0xD3, 0xFE, "rol", "Ev,CL", 2, 2},       // ROL r/m16, CL
    {0xD0, 0xFE, "ror", "Eb,1", 2, 2},        // ROR r/m8, 1
    {0xD1, 0xFE, "ror", "Ev,1", 2, 2},        // ROR r/m16, 1
    {0xD2, 0xFE, "ror", "Eb,CL", 2, 2},       // ROR r/m8, CL
    {0xD3, 0xFE, "ror", "Ev,CL", 2, 2},       // ROR r/m16, CL
    {0xD0, 0xFE, "rcl", "Eb,1", 2, 2},        // RCL r/m8, 1
    {0xD1, 0xFE, "rcl", "Ev,1", 2, 2},        // RCL r/m16, 1
    {0xD2, 0xFE, "rcl", "Eb,CL", 2, 2},       // RCL r/m8, CL
    {0xD3, 0xFE, "rcl", "Ev,CL", 2, 2},       // RCL r/m16, CL
    {0xD0, 0xFE, "rcr", "Eb,1", 2, 2},        // RCR r/m8, 1
    {0xD1, 0xFE, "rcr", "Ev,1", 2, 2},        // RCR r/m16, 1
    {0xD2, 0xFE, "rcr", "Eb,CL", 2, 2},       // RCR r/m8, CL
    {0xD3, 0xFE, "rcr", "Ev,CL", 2, 2},       // RCR r/m16, CL
    {0xD0, 0xFE, "shl", "Eb,1", 2, 2},        // SHL r/m8, 1
    {0xD1, 0xFE, "shl", "Ev,1", 2, 2},        // SHL r/m16, 1
    {0xD2, 0xFE, "shl", "Eb,CL", 2, 2},       // SHL r/m8, CL
    {0xD3, 0xFE, "shl", "Ev,CL", 2, 2},       // SHL r/m16, CL
    {0xD0, 0xFE, "shr", "Eb,1", 2, 2},        // SHR r/m8, 1
    {0xD1, 0xFE, "shr", "Ev,1", 2, 2},        // SHR r/m16, 1
    {0xD2, 0xFE, "shr", "Eb,CL", 2, 2},       // SHR r/m8, CL
    {0xD3, 0xFE, "shr", "Ev,CL", 2, 2},       // SHR r/m16, CL
    {0xD0, 0xFE, "sar", "Eb,1", 2, 2},        // SAR r/m8, 1
    {0xD1, 0xFE, "sar", "Ev,1", 2, 2},        // SAR r/m16, 1
    {0xD2, 0xFE, "sar", "Eb,CL", 2, 2},       // SAR r/m8, CL
    {0xD3, 0xFE, "sar", "Ev,CL", 2, 2},       // SAR r/m16, CL
    
    // String instruction prefixes
    {0xF2, 0xFF, "repne", "", 1, 0},          // REPNE prefix
    {0xF3, 0xFF, "rep", "", 1, 0},            // REP/REPE prefix
    
    // Additional string instructions
    {0xAE, 0xFF, "scasb", "", 1, 0},          // SCAS AL, [DI]
    {0xAF, 0xFF, "scasw", "", 1, 0},          // SCAS AX, [DI]
    
    // Increment/decrement memory variants
    {0xFE, 0xFE, "inc", "Eb", 2, 1},          // INC r/m8
    {0xFF, 0xFE, "inc", "Ev", 2, 1},          // INC r/m16
    {0xFE, 0xFE, "dec", "Eb", 2, 1},          // DEC r/m8
    {0xFF, 0xFE, "dec", "Ev", 2, 1},          // DEC r/m16
    
    // Stack operations with memory
    {0xFF, 0xFE, "push", "Ev", 2, 1},         // PUSH r/m16
    {0x8F, 0xFF, "pop", "Ev", 2, 1},          // POP r/m16
    
    // All registers push/pop
    {0x60, 0xFF, "pusha", "", 1, 0},          // PUSHA
    {0x61, 0xFF, "popa", "", 1, 0},           // POPA
    
    // Multiplication and division
    {0xF6, 0xFE, "mul", "Eb", 2, 1},          // MUL r/m8
    {0xF7, 0xFE, "mul", "Ev", 2, 1},          // MUL r/m16
    {0xF6, 0xFE, "imul", "Eb", 2, 1},         // IMUL r/m8
    {0xF7, 0xFE, "imul", "Ev", 2, 1},         // IMUL r/m16
    {0xF6, 0xFE, "div", "Eb", 2, 1},          // DIV r/m8
    {0xF7, 0xFE, "div", "Ev", 2, 1},          // DIV r/m16
    {0xF6, 0xFE, "idiv", "Eb", 2, 1},         // IDIV r/m8
    {0xF7, 0xFE, "idiv", "Ev", 2, 1},         // IDIV r/m16
    
    // BCD and ASCII arithmetic
    {0x37, 0xFF, "aaa", "", 1, 0},            // AAA
    {0x3F, 0xFF, "aas", "", 1, 0},            // AAS
    {0xD4, 0xFF, "aam", "", 2, 0},            // AAM
    {0xD5, 0xFF, "aad", "", 2, 0},            // AAD
    {0x27, 0xFF, "daa", "", 1, 0},            // DAA
    {0x2F, 0xFF, "das", "", 1, 0},            // DAS
    
    // Flag manipulation
    {0x9F, 0xFF, "lahf", "", 1, 0},           // LAHF
    {0x9E, 0xFF, "sahf", "", 1, 0},           // SAHF
    
    // Far jumps and calls
    {0xEA, 0xFF, "jmp", "Ap", 5, 1},          // JMP ptr16:16
    {0x9A, 0xFF, "call", "Ap", 5, 1},         // CALL ptr16:16
    {0xCB, 0xFF, "retf", "", 1, 0},           // RETF
    {0xCA, 0xFF, "retf", "Iw", 3, 1},         // RETF imm16
    
    // Additional system instructions
    {0xCE, 0xFF, "into", "", 1, 0},           // INTO
    {0xF0, 0xFF, "lock", "", 1, 0},           // LOCK prefix
    {0xF1, 0xFF, "icebp", "", 1, 0},          // ICE breakpoint
    
    // Sentinel
    {0x00, 0x00, NULL, NULL, 0, 0}           // Sentinel
};

const char* x86_real_get_register_name(int reg_num) {
    if (reg_num >= 0 && reg_num < 8) {
        return reg16_names[reg_num];
    }
    return "unknown";
}

uint32_t real_mode_linear_address(uint16_t segment, uint16_t offset) {
    return (uint32_t)(segment << 4) + offset;
}

void real_mode_parse_address(uint32_t linear, uint16_t *segment, uint16_t *offset) {
    *segment = (uint16_t)(linear >> 4);
    *offset = (uint16_t)(linear & 0xF);
}

int is_real_mode_instruction(uint8_t opcode) {
    // Check if this is a real mode specific instruction
    switch (opcode) {
        case 0xCF: // IRET (16-bit version)
            return 1;
        default:
            return 0;
    }
}

static const instruction_def_t* find_real_instruction(uint8_t opcode) {
    for (int i = 0; x86_real_instructions[i].mnemonic != NULL; i++) {
        if ((opcode & x86_real_instructions[i].mask) == (x86_real_instructions[i].opcode & x86_real_instructions[i].mask)) {
            return &x86_real_instructions[i];
        }
    }
    return NULL;
}

int x86_real_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr) {
    if (max_bytes == 0) return 0;
    
    uint8_t opcode = bytes[0];
    const instruction_def_t *def = find_real_instruction(opcode);
    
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
    
    // Handle immediate operands (16-bit focused)
    if (strstr(def->format, "Ib")) {
        // 8-bit immediate
        if (offset < (int)max_bytes) {
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = bytes[offset];
            instr->operands[instr->operand_count].size = 1;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Iw")) {
        // 16-bit immediate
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
            instr->operands[instr->operand_count].value = (address + offset + 1 + rel) & 0xFFFF; // 16-bit wrap
            instr->operands[instr->operand_count].size = 2;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Jw")) {
        // 16-bit relative jump
        if (offset + 1 < (int)max_bytes) {
            int16_t rel = (int16_t)(bytes[offset] | (bytes[offset + 1] << 8));
            instr->operands[instr->operand_count].type = OP_REL;
            instr->operands[instr->operand_count].value = (address + offset + 2 + rel) & 0xFFFF; // 16-bit wrap
            instr->operands[instr->operand_count].size = 2;
            instr->operand_count++;
            offset += 2;
        }
    }
    
    // Handle register operands encoded in opcode
    if (strstr(def->format, "AX") || strstr(def->format, "CX") || 
        strstr(def->format, "DX") || strstr(def->format, "BX") ||
        strstr(def->format, "SP") || strstr(def->format, "BP") ||
        strstr(def->format, "SI") || strstr(def->format, "DI")) {
        
        int reg_num = opcode & 0x7;
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = reg_num;
        instr->operands[instr->operand_count].size = 2; // 16-bit registers
        instr->operand_count++;
    }
    
    instr->length = offset;
    return offset;
}

void x86_real_print_instruction(const decoded_instruction_t *instr) {
    printf("%s", instr->mnemonic);
    
    for (int i = 0; i < instr->operand_count; i++) {
        if (i == 0) printf(" ");
        else printf(", ");
        
        switch (instr->operands[i].type) {
            case OP_REG:
                if (instr->operands[i].size == 1) {
                    printf("%s", reg8_names[instr->operands[i].value & 7]);
                } else {
                    printf("%s", reg16_names[instr->operands[i].value & 7]);
                }
                break;
            case OP_IMM:
                if (instr->operands[i].size == 1) {
                    printf("0x%02X", instr->operands[i].value);
                } else {
                    printf("0x%04X", instr->operands[i].value);
                }
                break;
            case OP_REL:
                printf("0x%04X", instr->operands[i].value & 0xFFFF);
                break;
            case OP_MEM:
                printf("[0x%04X]", instr->operands[i].value & 0xFFFF);
                break;
            default:
                printf("?");
                break;
        }
    }
}

int x86_real_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output) {
    if (!instruction || !output || max_output == 0) return -1;
    
    // Handle simple real mode instructions
    if (strcmp(instruction, "nop") == 0) {
        output[0] = 0x90;
        return 1;
    } else if (strcmp(instruction, "ret") == 0) {
        output[0] = 0xC3;
        return 1;
    } else if (strcmp(instruction, "iret") == 0) {
        output[0] = 0xCF;
        return 1;
    } else if (strcmp(instruction, "hlt") == 0) {
        output[0] = 0xF4;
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
const arch_interface_t x86_real_interface = {
    .disassemble = x86_real_disassemble,
    .assemble = x86_real_assemble,
    .print_instruction = x86_real_print_instruction,
    .get_register_name = x86_real_get_register_name
};
