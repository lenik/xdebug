#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../include/arch/x86_prot_instructions.h"

// x86 Protected Mode register names
static const char* reg32_names[] = {
    "eax", "ecx", "edx", "ebx", "esp", "ebp", "esi", "edi"
};

static const char* reg16_names[] = {
    "ax", "cx", "dx", "bx", "sp", "bp", "si", "di"
};

static const char* reg8_names[] = {
    "al", "cl", "dl", "bl", "ah", "ch", "dh", "bh"
};

// Protected mode instruction table (32-bit focused)
static const instruction_def_t x86_prot_instructions[] = {
    // Data Movement Instructions (32-bit default)
    {0x88, 0xFF, "mov", "Eb,Gb", 2, 2},      // MOV r/m8, r8
    {0x89, 0xFF, "mov", "Ed,Gd", 2, 2},      // MOV r/m32, r32
    {0x8A, 0xFF, "mov", "Gb,Eb", 2, 2},      // MOV r8, r/m8
    {0x8B, 0xFF, "mov", "Gd,Ed", 2, 2},      // MOV r32, r/m32
    {0xB0, 0xF8, "mov", "AL,Ib", 2, 2},      // MOV AL, imm8
    {0xB1, 0xF8, "mov", "CL,Ib", 2, 2},      // MOV CL, imm8
    {0xB2, 0xF8, "mov", "DL,Ib", 2, 2},      // MOV DL, imm8
    {0xB3, 0xF8, "mov", "BL,Ib", 2, 2},      // MOV BL, imm8
    {0xB4, 0xF8, "mov", "AH,Ib", 2, 2},      // MOV AH, imm8
    {0xB5, 0xF8, "mov", "CH,Ib", 2, 2},      // MOV CH, imm8
    {0xB6, 0xF8, "mov", "DH,Ib", 2, 2},      // MOV DH, imm8
    {0xB7, 0xF8, "mov", "BH,Ib", 2, 2},      // MOV BH, imm8
    {0xB8, 0xF8, "mov", "EAX,Id", 5, 2},     // MOV EAX, imm32
    {0xB9, 0xF8, "mov", "ECX,Id", 5, 2},     // MOV ECX, imm32
    {0xBA, 0xF8, "mov", "EDX,Id", 5, 2},     // MOV EDX, imm32
    {0xBB, 0xF8, "mov", "EBX,Id", 5, 2},     // MOV EBX, imm32
    {0xBC, 0xF8, "mov", "ESP,Id", 5, 2},     // MOV ESP, imm32
    {0xBD, 0xF8, "mov", "EBP,Id", 5, 2},     // MOV EBP, imm32
    {0xBE, 0xF8, "mov", "ESI,Id", 5, 2},     // MOV ESI, imm32
    {0xBF, 0xF8, "mov", "EDI,Id", 5, 2},     // MOV EDI, imm32
    
    // Arithmetic Instructions (32-bit)
    {0x00, 0xFF, "add", "Eb,Gb", 2, 2},      // ADD r/m8, r8
    {0x01, 0xFF, "add", "Ed,Gd", 2, 2},      // ADD r/m32, r32
    {0x02, 0xFF, "add", "Gb,Eb", 2, 2},      // ADD r8, r/m8
    {0x03, 0xFF, "add", "Gd,Ed", 2, 2},      // ADD r32, r/m32
    {0x04, 0xFF, "add", "AL,Ib", 2, 2},      // ADD AL, imm8
    {0x05, 0xFF, "add", "EAX,Id", 5, 2},     // ADD EAX, imm32
    
    // SUB Instructions (32-bit)
    {0x28, 0xFF, "sub", "Eb,Gb", 2, 2},      // SUB r/m8, r8
    {0x29, 0xFF, "sub", "Ed,Gd", 2, 2},      // SUB r/m32, r32
    {0x2A, 0xFF, "sub", "Gb,Eb", 2, 2},      // SUB r8, r/m8
    {0x2B, 0xFF, "sub", "Gd,Ed", 2, 2},      // SUB r32, r/m32
    {0x2C, 0xFF, "sub", "AL,Ib", 2, 2},      // SUB AL, imm8
    {0x2D, 0xFF, "sub", "EAX,Id", 5, 2},     // SUB EAX, imm32
    
    // CMP Instructions (32-bit)
    {0x38, 0xFF, "cmp", "Eb,Gb", 2, 2},      // CMP r/m8, r8
    {0x39, 0xFF, "cmp", "Ed,Gd", 2, 2},      // CMP r/m32, r32
    {0x3A, 0xFF, "cmp", "Gb,Eb", 2, 2},      // CMP r8, r/m8
    {0x3B, 0xFF, "cmp", "Gd,Ed", 2, 2},      // CMP r32, r/m32
    {0x3C, 0xFF, "cmp", "AL,Ib", 2, 2},      // CMP AL, imm8
    {0x3D, 0xFF, "cmp", "EAX,Id", 5, 2},     // CMP EAX, imm32
    
    // AND Instructions (32-bit)
    {0x20, 0xFF, "and", "Eb,Gb", 2, 2},      // AND r/m8, r8
    {0x21, 0xFF, "and", "Ed,Gd", 2, 2},      // AND r/m32, r32
    {0x22, 0xFF, "and", "Gb,Eb", 2, 2},      // AND r8, r/m8
    {0x23, 0xFF, "and", "Gd,Ed", 2, 2},      // AND r32, r/m32
    {0x24, 0xFF, "and", "AL,Ib", 2, 2},      // AND AL, imm8
    {0x25, 0xFF, "and", "EAX,Id", 5, 2},     // AND EAX, imm32
    
    // OR Instructions (32-bit)
    {0x08, 0xFF, "or", "Eb,Gb", 2, 2},       // OR r/m8, r8
    {0x09, 0xFF, "or", "Ed,Gd", 2, 2},       // OR r/m32, r32
    {0x0A, 0xFF, "or", "Gb,Eb", 2, 2},       // OR r8, r/m8
    {0x0B, 0xFF, "or", "Gd,Ed", 2, 2},       // OR r32, r/m32
    {0x0C, 0xFF, "or", "AL,Ib", 2, 2},       // OR AL, imm8
    {0x0D, 0xFF, "or", "EAX,Id", 5, 2},      // OR EAX, imm32
    
    // XOR Instructions (32-bit)
    {0x30, 0xFF, "xor", "Eb,Gb", 2, 2},      // XOR r/m8, r8
    {0x31, 0xFF, "xor", "Ed,Gd", 2, 2},      // XOR r/m32, r32
    {0x32, 0xFF, "xor", "Gb,Eb", 2, 2},      // XOR r8, r/m8
    {0x33, 0xFF, "xor", "Gd,Ed", 2, 2},      // XOR r32, r/m32
    {0x34, 0xFF, "xor", "AL,Ib", 2, 2},      // XOR AL, imm8
    {0x35, 0xFF, "xor", "EAX,Id", 5, 2},     // XOR EAX, imm32
    
    // INC/DEC Instructions (32-bit)
    {0x40, 0xF8, "inc", "EAX", 1, 1},        // INC EAX
    {0x41, 0xF8, "inc", "ECX", 1, 1},        // INC ECX
    {0x42, 0xF8, "inc", "EDX", 1, 1},        // INC EDX
    {0x43, 0xF8, "inc", "EBX", 1, 1},        // INC EBX
    {0x44, 0xF8, "inc", "ESP", 1, 1},        // INC ESP
    {0x45, 0xF8, "inc", "EBP", 1, 1},        // INC EBP
    {0x46, 0xF8, "inc", "ESI", 1, 1},        // INC ESI
    {0x47, 0xF8, "inc", "EDI", 1, 1},        // INC EDI
    
    {0x48, 0xF8, "dec", "EAX", 1, 1},        // DEC EAX
    {0x49, 0xF8, "dec", "ECX", 1, 1},        // DEC ECX
    {0x4A, 0xF8, "dec", "EDX", 1, 1},        // DEC EDX
    {0x4B, 0xF8, "dec", "EBX", 1, 1},        // DEC EBX
    {0x4C, 0xF8, "dec", "ESP", 1, 1},        // DEC ESP
    {0x4D, 0xF8, "dec", "EBP", 1, 1},        // DEC EBP
    {0x4E, 0xF8, "dec", "ESI", 1, 1},        // DEC ESI
    {0x4F, 0xF8, "dec", "EDI", 1, 1},        // DEC EDI
    
    // Control Flow Instructions (32-bit)
    {0xE8, 0xFF, "call", "Jz", 5, 1},        // CALL rel32
    {0xE9, 0xFF, "jmp", "Jz", 5, 1},         // JMP rel32
    {0xEB, 0xFF, "jmp", "Jb", 2, 1},         // JMP rel8
    {0xC3, 0xFF, "ret", "", 1, 0},           // RET
    {0xC2, 0xFF, "ret", "Iw", 3, 1},         // RET imm16
    
    // Conditional Jumps (32-bit)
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
    
    // System Instructions (32-bit)
    {0x90, 0xFF, "nop", "", 1, 0},           // NOP
    {0xCC, 0xFF, "int3", "", 1, 0},          // INT 3
    {0xCD, 0xFF, "int", "Ib", 2, 1},         // INT imm8
    {0xF4, 0xFF, "hlt", "", 1, 0},           // HLT
    {0xCF, 0xFF, "iret", "", 1, 0},          // IRET (32-bit)
    
    // Flag Instructions
    {0xF8, 0xFF, "clc", "", 1, 0},           // CLC
    {0xF9, 0xFF, "stc", "", 1, 0},           // STC
    {0xFA, 0xFF, "cli", "", 1, 0},           // CLI
    {0xFB, 0xFF, "sti", "", 1, 0},           // STI
    {0xFC, 0xFF, "cld", "", 1, 0},           // CLD
    {0xFD, 0xFF, "std", "", 1, 0},           // STD
    
    // String Instructions (32-bit)
    {0xA4, 0xFF, "movsb", "", 1, 0},         // MOVSB
    {0xA5, 0xFF, "movsd", "", 1, 0},         // MOVSD (32-bit)
    {0xAA, 0xFF, "stosb", "", 1, 0},         // STOSB
    {0xAB, 0xFF, "stosd", "", 1, 0},         // STOSD (32-bit)
    {0xAC, 0xFF, "lodsb", "", 1, 0},         // LODSB
    {0xAD, 0xFF, "lodsd", "", 1, 0},         // LODSD (32-bit)
    {0xA6, 0xFF, "cmpsb", "", 1, 0},         // CMPSB
    {0xA7, 0xFF, "cmpsd", "", 1, 0},         // CMPSD (32-bit)
    
    // I/O Instructions
    {0xE4, 0xFF, "in", "AL,Ib", 2, 2},       // IN AL, imm8
    {0xE5, 0xFF, "in", "EAX,Ib", 2, 2},      // IN EAX, imm8
    {0xEC, 0xFF, "in", "AL,DX", 1, 2},       // IN AL, DX
    {0xED, 0xFF, "in", "EAX,DX", 1, 2},      // IN EAX, DX
    {0xE6, 0xFF, "out", "Ib,AL", 2, 2},      // OUT imm8, AL
    {0xE7, 0xFF, "out", "Ib,EAX", 2, 2},     // OUT imm8, EAX
    {0xEE, 0xFF, "out", "DX,AL", 1, 2},      // OUT DX, AL
    {0xEF, 0xFF, "out", "DX,EAX", 1, 2},     // OUT DX, EAX
    
    // Stack Operations (32-bit)
    {0x50, 0xF8, "push", "EAX", 1, 1},       // PUSH EAX
    {0x51, 0xF8, "push", "ECX", 1, 1},       // PUSH ECX
    {0x52, 0xF8, "push", "EDX", 1, 1},       // PUSH EDX
    {0x53, 0xF8, "push", "EBX", 1, 1},       // PUSH EBX
    {0x54, 0xF8, "push", "ESP", 1, 1},       // PUSH ESP
    {0x55, 0xF8, "push", "EBP", 1, 1},       // PUSH EBP
    {0x56, 0xF8, "push", "ESI", 1, 1},       // PUSH ESI
    {0x57, 0xF8, "push", "EDI", 1, 1},       // PUSH EDI
    
    {0x58, 0xF8, "pop", "EAX", 1, 1},        // POP EAX
    {0x59, 0xF8, "pop", "ECX", 1, 1},        // POP ECX
    {0x5A, 0xF8, "pop", "EDX", 1, 1},        // POP EDX
    {0x5B, 0xF8, "pop", "EBX", 1, 1},        // POP EBX
    {0x5C, 0xF8, "pop", "ESP", 1, 1},        // POP ESP
    {0x5D, 0xF8, "pop", "EBP", 1, 1},        // POP EBP
    {0x5E, 0xF8, "pop", "ESI", 1, 1},        // POP ESI
    {0x5F, 0xF8, "pop", "EDI", 1, 1},        // POP EDI
    
    // Control Flow (32-bit addresses)
    {0xE8, 0xFF, "call", "Jd", 5, 1},        // CALL rel32
    {0xE9, 0xFF, "jmp", "Jd", 5, 1},         // JMP rel32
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
    
    // Protected mode specific instructions
    {0xCF, 0xFF, "iretd", "", 1, 0},         // IRETD (32-bit)
    
    // Extended conditional jumps (32-bit displacement)
    {0x0F, 0xFF, "jo", "Jz", 6, 1},          // JO rel32 (0F 80)
    {0x0F, 0xFF, "jno", "Jz", 6, 1},         // JNO rel32 (0F 81)
    {0x0F, 0xFF, "jb", "Jz", 6, 1},          // JB rel32 (0F 82)
    {0x0F, 0xFF, "jnb", "Jz", 6, 1},         // JNB rel32 (0F 83)
    {0x0F, 0xFF, "jz", "Jz", 6, 1},          // JZ rel32 (0F 84)
    {0x0F, 0xFF, "jnz", "Jz", 6, 1},         // JNZ rel32 (0F 85)
    {0x0F, 0xFF, "jbe", "Jz", 6, 1},         // JBE rel32 (0F 86)
    {0x0F, 0xFF, "ja", "Jz", 6, 1},          // JA rel32 (0F 87)
    {0x0F, 0xFF, "js", "Jz", 6, 1},          // JS rel32 (0F 88)
    {0x0F, 0xFF, "jns", "Jz", 6, 1},         // JNS rel32 (0F 89)
    {0x0F, 0xFF, "jp", "Jz", 6, 1},          // JP rel32 (0F 8A)
    {0x0F, 0xFF, "jnp", "Jz", 6, 1},         // JNP rel32 (0F 8B)
    {0x0F, 0xFF, "jl", "Jz", 6, 1},          // JL rel32 (0F 8C)
    {0x0F, 0xFF, "jge", "Jz", 6, 1},         // JGE rel32 (0F 8D)
    {0x0F, 0xFF, "jle", "Jz", 6, 1},         // JLE rel32 (0F 8E)
    {0x0F, 0xFF, "jg", "Jz", 6, 1},          // JG rel32 (0F 8F)
    
    // Shift and rotate instructions
    {0xD0, 0xFE, "rol", "Eb,1", 2, 2},       // ROL r/m8, 1
    {0xD1, 0xFE, "rol", "Ev,1", 2, 2},       // ROL r/m32, 1
    {0xD2, 0xFE, "rol", "Eb,CL", 2, 2},      // ROL r/m8, CL
    {0xD3, 0xFE, "rol", "Ev,CL", 2, 2},      // ROL r/m32, CL
    {0xD0, 0xFE, "ror", "Eb,1", 2, 2},       // ROR r/m8, 1
    {0xD1, 0xFE, "ror", "Ev,1", 2, 2},       // ROR r/m32, 1
    {0xD2, 0xFE, "ror", "Eb,CL", 2, 2},      // ROR r/m8, CL
    {0xD3, 0xFE, "ror", "Ev,CL", 2, 2},      // ROR r/m32, CL
    {0xD0, 0xFE, "rcl", "Eb,1", 2, 2},       // RCL r/m8, 1
    {0xD1, 0xFE, "rcl", "Ev,1", 2, 2},       // RCL r/m32, 1
    {0xD2, 0xFE, "rcl", "Eb,CL", 2, 2},      // RCL r/m8, CL
    {0xD3, 0xFE, "rcl", "Ev,CL", 2, 2},      // RCL r/m32, CL
    {0xD0, 0xFE, "rcr", "Eb,1", 2, 2},       // RCR r/m8, 1
    {0xD1, 0xFE, "rcr", "Ev,1", 2, 2},       // RCR r/m32, 1
    {0xD2, 0xFE, "rcr", "Eb,CL", 2, 2},      // RCR r/m8, CL
    {0xD3, 0xFE, "rcr", "Ev,CL", 2, 2},      // RCR r/m32, CL
    {0xD0, 0xFE, "shl", "Eb,1", 2, 2},       // SHL r/m8, 1
    {0xD1, 0xFE, "shl", "Ev,1", 2, 2},       // SHL r/m32, 1
    {0xD2, 0xFE, "shl", "Eb,CL", 2, 2},      // SHL r/m8, CL
    {0xD3, 0xFE, "shl", "Ev,CL", 2, 2},      // SHL r/m32, CL
    {0xD0, 0xFE, "shr", "Eb,1", 2, 2},       // SHR r/m8, 1
    {0xD1, 0xFE, "shr", "Ev,1", 2, 2},       // SHR r/m32, 1
    {0xD2, 0xFE, "shr", "Eb,CL", 2, 2},      // SHR r/m8, CL
    {0xD3, 0xFE, "shr", "Ev,CL", 2, 2},      // SHR r/m32, CL
    {0xD0, 0xFE, "sar", "Eb,1", 2, 2},       // SAR r/m8, 1
    {0xD1, 0xFE, "sar", "Ev,1", 2, 2},       // SAR r/m32, 1
    {0xD2, 0xFE, "sar", "Eb,CL", 2, 2},      // SAR r/m8, CL
    {0xD3, 0xFE, "sar", "Ev,CL", 2, 2},      // SAR r/m32, CL
    {0xC0, 0xFE, "shl", "Eb,Ib", 3, 2},      // SHL r/m8, imm8
    {0xC1, 0xFE, "shl", "Ev,Ib", 3, 2},      // SHL r/m32, imm8
    {0xC0, 0xFE, "shr", "Eb,Ib", 3, 2},      // SHR r/m8, imm8
    {0xC1, 0xFE, "shr", "Ev,Ib", 3, 2},      // SHR r/m32, imm8
    
    // Multiplication and division
    {0xF6, 0xFE, "mul", "Eb", 2, 1},         // MUL r/m8
    {0xF7, 0xFE, "mul", "Ev", 2, 1},         // MUL r/m32
    {0xF6, 0xFE, "imul", "Eb", 2, 1},        // IMUL r/m8
    {0xF7, 0xFE, "imul", "Ev", 2, 1},        // IMUL r/m32
    {0x69, 0xFF, "imul", "Gv,Ev,Iz", 6, 3},  // IMUL r32, r/m32, imm32
    {0x6B, 0xFF, "imul", "Gv,Ev,Ib", 3, 3},  // IMUL r32, r/m32, imm8
    {0xF6, 0xFE, "div", "Eb", 2, 1},         // DIV r/m8
    {0xF7, 0xFE, "div", "Ev", 2, 1},         // DIV r/m32
    {0xF6, 0xFE, "idiv", "Eb", 2, 1},        // IDIV r/m8
    {0xF7, 0xFE, "idiv", "Ev", 2, 1},        // IDIV r/m32
    
    // Memory addressing variants
    {0xA0, 0xFF, "mov", "AL,Ob", 5, 2},      // MOV AL, moffs8
    {0xA1, 0xFF, "mov", "EAX,Ov", 5, 2},     // MOV EAX, moffs32
    {0xA2, 0xFF, "mov", "Ob,AL", 5, 2},      // MOV moffs8, AL
    {0xA3, 0xFF, "mov", "Ov,EAX", 5, 2},     // MOV moffs32, EAX
    
    // Sign/zero extension
    {0x0F, 0xFF, "movsx", "Gv,Eb", 3, 2},    // MOVSX r32, r/m8 (0F BE)
    {0x0F, 0xFF, "movsx", "Gv,Ew", 3, 2},    // MOVSX r32, r/m16 (0F BF)
    {0x0F, 0xFF, "movzx", "Gv,Eb", 3, 2},    // MOVZX r32, r/m8 (0F B6)
    {0x0F, 0xFF, "movzx", "Gv,Ew", 3, 2},    // MOVZX r32, r/m16 (0F B7)
    
    // Stack operations with immediate
    {0x68, 0xFF, "push", "Iz", 5, 1},        // PUSH imm32
    {0x6A, 0xFF, "push", "Ib", 2, 1},        // PUSH imm8 (sign extended)
    
    // Additional stack operations
    {0x60, 0xFF, "pushad", "", 1, 0},        // PUSHAD
    {0x61, 0xFF, "popad", "", 1, 0},         // POPAD
    {0xFF, 0xFE, "push", "Ev", 2, 1},        // PUSH r/m32
    {0x8F, 0xFF, "pop", "Ev", 2, 1},         // POP r/m32
    
    // Increment/decrement memory variants
    {0xFE, 0xFE, "inc", "Eb", 2, 1},         // INC r/m8
    {0xFF, 0xFE, "inc", "Ev", 2, 1},         // INC r/m32
    {0xFE, 0xFE, "dec", "Eb", 2, 1},         // DEC r/m8
    {0xFF, 0xFE, "dec", "Ev", 2, 1},         // DEC r/m32
    
    // Call/jump with register/memory
    {0xFF, 0xFE, "call", "Ev", 2, 1},        // CALL r/m32
    {0xFF, 0xFE, "jmp", "Ev", 2, 1},         // JMP r/m32
    
    // String instruction prefixes
    {0xF2, 0xFF, "repne", "", 1, 0},         // REPNE prefix
    {0xF3, 0xFF, "rep", "", 1, 0},           // REP/REPE prefix
    
    // Additional string instructions
    {0xAE, 0xFF, "scasb", "", 1, 0},         // SCAS AL, [EDI]
    {0xAF, 0xFF, "scasd", "", 1, 0},         // SCAS EAX, [EDI]
    
    // Advanced I/O instructions
    {0x6C, 0xFF, "insb", "", 1, 0},          // INS BYTE PTR [EDI], DX
    {0x6D, 0xFF, "insd", "", 1, 0},          // INS DWORD PTR [EDI], DX
    {0x6E, 0xFF, "outsb", "", 1, 0},         // OUTS DX, BYTE PTR [ESI]
    {0x6F, 0xFF, "outsd", "", 1, 0},         // OUTS DX, DWORD PTR [ESI]
    
    // Flag operations
    {0x9F, 0xFF, "lahf", "", 1, 0},          // LAHF
    {0x9E, 0xFF, "sahf", "", 1, 0},          // SAHF
    {0x9C, 0xFF, "pushfd", "", 1, 0},        // PUSHFD
    {0x9D, 0xFF, "popfd", "", 1, 0},         // POPFD
    
    // Bit manipulation instructions
    {0x0F, 0xFF, "bt", "Ev,Gv", 3, 2},       // BT r/m32, r32 (0F A3)
    {0x0F, 0xFF, "btc", "Ev,Gv", 3, 2},      // BTC r/m32, r32 (0F BB)
    {0x0F, 0xFF, "btr", "Ev,Gv", 3, 2},      // BTR r/m32, r32 (0F B3)
    {0x0F, 0xFF, "bts", "Ev,Gv", 3, 2},      // BTS r/m32, r32 (0F AB)
    {0x0F, 0xFF, "bsf", "Gv,Ev", 3, 2},      // BSF r32, r/m32 (0F BC)
    {0x0F, 0xFF, "bsr", "Gv,Ev", 3, 2},      // BSR r32, r/m32 (0F BD)
    
    // Conditional move instructions
    {0x0F, 0xFF, "cmovo", "Gv,Ev", 3, 2},    // CMOVO r32, r/m32 (0F 40)
    {0x0F, 0xFF, "cmovno", "Gv,Ev", 3, 2},   // CMOVNO r32, r/m32 (0F 41)
    {0x0F, 0xFF, "cmovb", "Gv,Ev", 3, 2},    // CMOVB r32, r/m32 (0F 42)
    {0x0F, 0xFF, "cmovnb", "Gv,Ev", 3, 2},   // CMOVNB r32, r/m32 (0F 43)
    {0x0F, 0xFF, "cmovz", "Gv,Ev", 3, 2},    // CMOVZ r32, r/m32 (0F 44)
    {0x0F, 0xFF, "cmovnz", "Gv,Ev", 3, 2},   // CMOVNZ r32, r/m32 (0F 45)
    
    // Set byte on condition instructions
    {0x0F, 0xFF, "seto", "Eb", 3, 1},        // SETO r/m8 (0F 90)
    {0x0F, 0xFF, "setno", "Eb", 3, 1},       // SETNO r/m8 (0F 91)
    {0x0F, 0xFF, "setb", "Eb", 3, 1},        // SETB r/m8 (0F 92)
    {0x0F, 0xFF, "setnb", "Eb", 3, 1},       // SETNB r/m8 (0F 93)
    {0x0F, 0xFF, "setz", "Eb", 3, 1},        // SETZ r/m8 (0F 94)
    {0x0F, 0xFF, "setnz", "Eb", 3, 1},       // SETNZ r/m8 (0F 95)
    
    // Sentinel
    {0x00, 0x00, NULL, NULL, 0, 0}           // Sentinel
};

const char* x86_prot_get_register_name(int reg_num) {
    if (reg_num >= 0 && reg_num < 8) {
        return reg32_names[reg_num];
    }
    return "unknown";
}

int is_prot_mode_instruction(uint8_t opcode) {
    switch (opcode) {
        case 0xCF: // IRETD (32-bit version)
            return 1;
        default:
            return 0;
    }
}

static const instruction_def_t* find_prot_instruction(uint8_t opcode) {
    for (int i = 0; x86_prot_instructions[i].mnemonic != NULL; i++) {
        if ((opcode & x86_prot_instructions[i].mask) == (x86_prot_instructions[i].opcode & x86_prot_instructions[i].mask)) {
            return &x86_prot_instructions[i];
        }
    }
    return NULL;
}

int x86_prot_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr) {
    if (max_bytes == 0) return 0;
    
    uint8_t opcode = bytes[0];
    const instruction_def_t *def = find_prot_instruction(opcode);
    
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
    
    // Handle immediate operands (32-bit focused)
    if (strstr(def->format, "Ib")) {
        // 8-bit immediate
        if (offset < (int)max_bytes) {
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = bytes[offset];
            instr->operands[instr->operand_count].size = 1;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Id")) {
        // 32-bit immediate
        if (offset + 3 < (int)max_bytes) {
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = bytes[offset] | (bytes[offset + 1] << 8) |
                                                        (bytes[offset + 2] << 16) | (bytes[offset + 3] << 24);
            instr->operands[instr->operand_count].size = 4;
            instr->operand_count++;
            offset += 4;
        }
    } else if (strstr(def->format, "Jb")) {
        // 8-bit relative jump
        if (offset < (int)max_bytes) {
            int8_t rel = (int8_t)bytes[offset];
            instr->operands[instr->operand_count].type = OP_REL;
            instr->operands[instr->operand_count].value = address + offset + 1 + rel;
            instr->operands[instr->operand_count].size = 4;
            instr->operand_count++;
            offset++;
        }
    } else if (strstr(def->format, "Jd")) {
        // 32-bit relative jump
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
    
    // Handle register operands encoded in opcode
    if (strstr(def->format, "EAX") || strstr(def->format, "ECX") || 
        strstr(def->format, "EDX") || strstr(def->format, "EBX") ||
        strstr(def->format, "ESP") || strstr(def->format, "EBP") ||
        strstr(def->format, "ESI") || strstr(def->format, "EDI")) {
        
        int reg_num = opcode & 0x7;
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = reg_num;
        instr->operands[instr->operand_count].size = 4; // 32-bit registers
        instr->operand_count++;
    }
    
    instr->length = offset;
    return offset;
}

void x86_prot_print_instruction(const decoded_instruction_t *instr) {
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
                printf("0x%08X", instr->operands[i].value);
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

int x86_prot_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output) {
    if (!instruction || !output || max_output == 0) return -1;
    
    // Handle simple protected mode instructions
    if (strcmp(instruction, "nop") == 0) {
        output[0] = 0x90;
        return 1;
    } else if (strcmp(instruction, "ret") == 0) {
        output[0] = 0xC3;
        return 1;
    } else if (strcmp(instruction, "iretd") == 0) {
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
const arch_interface_t x86_prot_interface = {
    .disassemble = x86_prot_disassemble,
    .assemble = x86_prot_assemble,
    .print_instruction = x86_prot_print_instruction,
    .get_register_name = x86_prot_get_register_name
};
