#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../include/arch/x86_long_instructions.h"

// x86 Long Mode register names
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

// Long mode instruction table (64-bit focused)
static const instruction_def_t x86_long_instructions[] = {
    // Data Movement Instructions (64-bit default with REX.W)
    {0x88, 0xFF, "mov", "Eb,Gb", 2, 2},      // MOV r/m8, r8
    {0x89, 0xFF, "mov", "Eq,Gq", 2, 2},      // MOV r/m64, r64
    {0x8A, 0xFF, "mov", "Gb,Eb", 2, 2},      // MOV r8, r/m8
    {0x8B, 0xFF, "mov", "Gq,Eq", 2, 2},      // MOV r64, r/m64
    {0xB0, 0xF8, "mov", "AL,Ib", 2, 2},      // MOV AL, imm8
    {0xB1, 0xF8, "mov", "CL,Ib", 2, 2},      // MOV CL, imm8
    {0xB2, 0xF8, "mov", "DL,Ib", 2, 2},      // MOV DL, imm8
    {0xB3, 0xF8, "mov", "BL,Ib", 2, 2},      // MOV BL, imm8
    {0xB4, 0xF8, "mov", "AH,Ib", 2, 2},      // MOV AH, imm8
    {0xB5, 0xF8, "mov", "CH,Ib", 2, 2},      // MOV CH, imm8
    {0xB6, 0xF8, "mov", "DH,Ib", 2, 2},      // MOV DH, imm8
    {0xB7, 0xF8, "mov", "BH,Ib", 2, 2},      // MOV BH, imm8
    {0xB8, 0xF8, "mov", "RAX,Iq", 9, 2},     // MOV RAX, imm64
    {0xB9, 0xF8, "mov", "RCX,Iq", 9, 2},     // MOV RCX, imm64
    {0xBA, 0xF8, "mov", "RDX,Iq", 9, 2},     // MOV RDX, imm64
    {0xBB, 0xF8, "mov", "RBX,Iq", 9, 2},     // MOV RBX, imm64
    {0xBC, 0xF8, "mov", "RSP,Iq", 9, 2},     // MOV RSP, imm64
    {0xBD, 0xF8, "mov", "RBP,Iq", 9, 2},     // MOV RBP, imm64
    {0xBE, 0xF8, "mov", "RSI,Iq", 9, 2},     // MOV RSI, imm64
    {0xBF, 0xF8, "mov", "RDI,Iq", 9, 2},     // MOV RDI, imm64
    
    // Arithmetic Instructions (64-bit)
    {0x00, 0xFF, "add", "Eb,Gb", 2, 2},      // ADD r/m8, r8
    {0x01, 0xFF, "add", "Eq,Gq", 2, 2},      // ADD r/m64, r64
    {0x02, 0xFF, "add", "Gb,Eb", 2, 2},      // ADD r8, r/m8
    {0x03, 0xFF, "add", "Gq,Eq", 2, 2},      // ADD r64, r/m64
    {0x04, 0xFF, "add", "AL,Ib", 2, 2},      // ADD AL, imm8
    {0x05, 0xFF, "add", "RAX,Id", 5, 2},     // ADD RAX, imm32 (sign-extended)
    
    {0x28, 0xFF, "sub", "Eb,Gb", 2, 2},      // SUB r/m8, r8
    {0x29, 0xFF, "sub", "Eq,Gq", 2, 2},      // SUB r/m64, r64
    {0x2A, 0xFF, "sub", "Gb,Eb", 2, 2},      // SUB r8, r/m8
    {0x2B, 0xFF, "sub", "Gq,Eq", 2, 2},      // SUB r64, r/m64
    {0x2C, 0xFF, "sub", "AL,Ib", 2, 2},      // SUB AL, imm8
    {0x2D, 0xFF, "sub", "RAX,Id", 5, 2},     // SUB RAX, imm32 (sign-extended)
    
    // Stack Operations (64-bit)
    {0x50, 0xF8, "push", "RAX", 1, 1},       // PUSH RAX
    {0x51, 0xF8, "push", "RCX", 1, 1},       // PUSH RCX
    {0x52, 0xF8, "push", "RDX", 1, 1},       // PUSH RDX
    {0x53, 0xF8, "push", "RBX", 1, 1},       // PUSH RBX
    {0x54, 0xF8, "push", "RSP", 1, 1},       // PUSH RSP
    {0x55, 0xF8, "push", "RBP", 1, 1},       // PUSH RBP
    {0x56, 0xF8, "push", "RSI", 1, 1},       // PUSH RSI
    {0x57, 0xF8, "push", "RDI", 1, 1},       // PUSH RDI
    
    {0x58, 0xF8, "pop", "RAX", 1, 1},        // POP RAX
    {0x59, 0xF8, "pop", "RCX", 1, 1},        // POP RCX
    {0x5A, 0xF8, "pop", "RDX", 1, 1},        // POP RDX
    {0x5B, 0xF8, "pop", "RBX", 1, 1},        // POP RBX
    {0x5C, 0xF8, "pop", "RSP", 1, 1},        // POP RSP
    {0x5D, 0xF8, "pop", "RBP", 1, 1},        // POP RBP
    {0x5E, 0xF8, "pop", "RSI", 1, 1},        // POP RSI
    {0x5F, 0xF8, "pop", "RDI", 1, 1},        // POP RDI
    
    // Control Flow (64-bit addresses)
    {0xE8, 0xFF, "call", "Jz", 5, 1},        // CALL rel32
    {0xE9, 0xFF, "jmp", "Jz", 5, 1},         // JMP rel32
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
    
    // 64-bit specific MOV instructions with extended registers
    {0x48, 0xF8, "mov", "RAX,Iq", 10, 2},    // MOV RAX, imm64 (REX.W + B8)
    {0x49, 0xF8, "mov", "RCX,Iq", 10, 2},    // MOV RCX, imm64 (REX.W + B9)
    {0x4A, 0xF8, "mov", "RDX,Iq", 10, 2},    // MOV RDX, imm64 (REX.W + BA)
    {0x4B, 0xF8, "mov", "RBX,Iq", 10, 2},    // MOV RBX, imm64 (REX.W + BB)
    {0x4C, 0xF8, "mov", "RSP,Iq", 10, 2},    // MOV RSP, imm64 (REX.W + BC)
    {0x4D, 0xF8, "mov", "RBP,Iq", 10, 2},    // MOV RBP, imm64 (REX.W + BD)
    {0x4E, 0xF8, "mov", "RSI,Iq", 10, 2},    // MOV RSI, imm64 (REX.W + BE)
    {0x4F, 0xF8, "mov", "RDI,Iq", 10, 2},    // MOV RDI, imm64 (REX.W + BF)
    
    // Extended register MOV instructions (R8-R15)
    {0x41, 0xF8, "mov", "R8,Iq", 10, 2},     // MOV R8, imm64 (REX.WB + B8)
    {0x41, 0xF8, "mov", "R9,Iq", 10, 2},     // MOV R9, imm64 (REX.WB + B9)
    {0x41, 0xF8, "mov", "R10,Iq", 10, 2},    // MOV R10, imm64 (REX.WB + BA)
    {0x41, 0xF8, "mov", "R11,Iq", 10, 2},    // MOV R11, imm64 (REX.WB + BB)
    {0x41, 0xF8, "mov", "R12,Iq", 10, 2},    // MOV R12, imm64 (REX.WB + BC)
    {0x41, 0xF8, "mov", "R13,Iq", 10, 2},    // MOV R13, imm64 (REX.WB + BD)
    {0x41, 0xF8, "mov", "R14,Iq", 10, 2},    // MOV R14, imm64 (REX.WB + BE)
    {0x41, 0xF8, "mov", "R15,Iq", 10, 2},    // MOV R15, imm64 (REX.WB + BF)
    
    // 64-bit arithmetic with REX.W prefix
    {0x48, 0xFF, "add", "Gq,Eq", 3, 2},      // ADD r64, r/m64 (REX.W + 01)
    {0x48, 0xFF, "sub", "Gq,Eq", 3, 2},      // SUB r64, r/m64 (REX.W + 29)
    {0x48, 0xFF, "cmp", "Gq,Eq", 3, 2},      // CMP r64, r/m64 (REX.W + 39)
    {0x48, 0xFF, "and", "Gq,Eq", 3, 2},      // AND r64, r/m64 (REX.W + 21)
    {0x48, 0xFF, "or", "Gq,Eq", 3, 2},       // OR r64, r/m64 (REX.W + 09)
    {0x48, 0xFF, "xor", "Gq,Eq", 3, 2},      // XOR r64, r/m64 (REX.W + 31)
    
    // 64-bit stack operations
    {0x50, 0xF8, "push", "RAX", 1, 1},       // PUSH RAX
    {0x51, 0xF8, "push", "RCX", 1, 1},       // PUSH RCX
    {0x52, 0xF8, "push", "RDX", 1, 1},       // PUSH RDX
    {0x53, 0xF8, "push", "RBX", 1, 1},       // PUSH RBX
    {0x54, 0xF8, "push", "RSP", 1, 1},       // PUSH RSP
    {0x55, 0xF8, "push", "RBP", 1, 1},       // PUSH RBP
    {0x56, 0xF8, "push", "RSI", 1, 1},       // PUSH RSI
    {0x57, 0xF8, "push", "RDI", 1, 1},       // PUSH RDI
    
    {0x58, 0xF8, "pop", "RAX", 1, 1},        // POP RAX
    {0x59, 0xF8, "pop", "RCX", 1, 1},        // POP RCX
    {0x5A, 0xF8, "pop", "RDX", 1, 1},        // POP RDX
    {0x5B, 0xF8, "pop", "RBX", 1, 1},        // POP RBX
    {0x5C, 0xF8, "pop", "RSP", 1, 1},        // POP RSP
    {0x5D, 0xF8, "pop", "RBP", 1, 1},        // POP RBP
    {0x5E, 0xF8, "pop", "RSI", 1, 1},        // POP RSI
    {0x5F, 0xF8, "pop", "RDI", 1, 1},        // POP RDI
    
    // Extended register PUSH/POP (R8-R15) with REX.B prefix
    {0x41, 0xF8, "push", "R8", 2, 1},        // PUSH R8 (REX.B + 50)
    {0x41, 0xF8, "push", "R9", 2, 1},        // PUSH R9 (REX.B + 51)
    {0x41, 0xF8, "push", "R10", 2, 1},       // PUSH R10 (REX.B + 52)
    {0x41, 0xF8, "push", "R11", 2, 1},       // PUSH R11 (REX.B + 53)
    {0x41, 0xF8, "push", "R12", 2, 1},       // PUSH R12 (REX.B + 54)
    {0x41, 0xF8, "push", "R13", 2, 1},       // PUSH R13 (REX.B + 55)
    {0x41, 0xF8, "push", "R14", 2, 1},       // PUSH R14 (REX.B + 56)
    {0x41, 0xF8, "push", "R15", 2, 1},       // PUSH R15 (REX.B + 57)
    
    {0x41, 0xF8, "pop", "R8", 2, 1},         // POP R8 (REX.B + 58)
    {0x41, 0xF8, "pop", "R9", 2, 1},         // POP R9 (REX.B + 59)
    {0x41, 0xF8, "pop", "R10", 2, 1},        // POP R10 (REX.B + 5A)
    {0x41, 0xF8, "pop", "R11", 2, 1},        // POP R11 (REX.B + 5B)
    {0x41, 0xF8, "pop", "R12", 2, 1},        // POP R12 (REX.B + 5C)
    {0x41, 0xF8, "pop", "R13", 2, 1},        // POP R13 (REX.B + 5D)
    {0x41, 0xF8, "pop", "R14", 2, 1},        // POP R14 (REX.B + 5E)
    {0x41, 0xF8, "pop", "R15", 2, 1},        // POP R15 (REX.B + 5F)
    
    // System instructions
    {0x90, 0xFF, "nop", "", 1, 0},           // NOP
    {0xCC, 0xFF, "int3", "", 1, 0},          // INT 3
    {0xCD, 0xFF, "int", "Ib", 2, 1},         // INT imm8
    {0xF4, 0xFF, "hlt", "", 1, 0},           // HLT
    {0x48, 0xFF, "iretq", "", 1, 0},         // IRETQ (64-bit)
    
    // 64-bit specific control flow
    {0xE8, 0xFF, "call", "Jz", 5, 1},        // CALL rel32 (64-bit displacement)
    {0xE9, 0xFF, "jmp", "Jz", 5, 1},         // JMP rel32 (64-bit displacement)
    // Extended conditional jumps (32-bit displacement, RIP-relative)
    {0x0F, 0xFF, "jo", "Jz", 6, 1},          // JO rel32 (0F 80)
    {0x0F, 0xFF, "jno", "Jz", 6, 1},         // JNO rel32 (0F 81)
    {0x0F, 0xFF, "jb", "Jz", 6, 1},          // JB rel32 (0F 82)
    {0x0F, 0xFF, "jnb", "Jz", 6, 1},         // JNB rel32 (0F 83)
    {0x0F, 0xFF, "jz", "Jz", 6, 1},          // JZ rel32 (0F 84)
    {0x0F, 0xFF, "jnz", "Jz", 6, 1},         // JNZ rel32 (0F 85)
    
    // 64-bit multiplication and division
    {0x48, 0xFF, "mul", "RAX,Ev", 3, 2},     // REX.W MUL r/m64
    {0x48, 0xFF, "imul", "RAX,Ev", 3, 2},    // REX.W IMUL r/m64
    {0x48, 0xFF, "div", "RAX,Ev", 3, 2},     // REX.W DIV r/m64
    {0x48, 0xFF, "idiv", "RAX,Ev", 3, 2},    // REX.W IDIV r/m64
    {0x48, 0xFF, "imul", "Gv,Ev,Iz", 7, 3}, // REX.W IMUL r64, r/m64, imm32
    
    // 64-bit shift and rotate instructions
    {0x48, 0xFF, "rol", "Ev,1", 3, 2},       // REX.W ROL r/m64, 1
    {0x48, 0xFF, "rol", "Ev,CL", 3, 2},      // REX.W ROL r/m64, CL
    {0x48, 0xFF, "ror", "Ev,1", 3, 2},       // REX.W ROR r/m64, 1
    {0x48, 0xFF, "ror", "Ev,CL", 3, 2},      // REX.W ROR r/m64, CL
    {0x48, 0xFF, "shl", "Ev,1", 3, 2},       // REX.W SHL r/m64, 1
    {0x48, 0xFF, "shl", "Ev,CL", 3, 2},      // REX.W SHL r/m64, CL
    {0x48, 0xFF, "shr", "Ev,1", 3, 2},       // REX.W SHR r/m64, 1
    {0x48, 0xFF, "shr", "Ev,CL", 3, 2},      // REX.W SHR r/m64, CL
    {0x48, 0xFF, "sar", "Ev,1", 3, 2},       // REX.W SAR r/m64, 1
    {0x48, 0xFF, "sar", "Ev,CL", 3, 2},      // REX.W SAR r/m64, CL
    {0x48, 0xFF, "shl", "Ev,Ib", 4, 2},      // REX.W SHL r/m64, imm8
    {0x48, 0xFF, "shr", "Ev,Ib", 4, 2},      // REX.W SHR r/m64, imm8
    
    // 64-bit string instructions
    {0x48, 0xFF, "movsq", "", 2, 0},         // REX.W MOVS (quadword)
    {0x48, 0xFF, "cmpsq", "", 2, 0},         // REX.W CMPS (quadword)
    {0x48, 0xFF, "stosq", "", 2, 0},         // REX.W STOS (quadword)
    {0x48, 0xFF, "lodsq", "", 2, 0},         // REX.W LODS (quadword)
    {0x48, 0xFF, "scasq", "", 2, 0},         // REX.W SCAS (quadword)
    
    // RIP-relative addressing (MOV)
    {0x48, 0xFF, "mov", "Gv,[RIP+Id]", 7, 2}, // REX.W MOV r64, [rip+disp32]
    {0x48, 0xFF, "mov", "[RIP+Id],Gv", 7, 2}, // REX.W MOV [rip+disp32], r64
    
    // 64-bit bit manipulation instructions
    {0x48, 0xFF, "bt", "Ev,Gv", 4, 2},       // REX.W BT r/m64, r64
    {0x48, 0xFF, "btc", "Ev,Gv", 4, 2},      // REX.W BTC r/m64, r64
    {0x48, 0xFF, "btr", "Ev,Gv", 4, 2},      // REX.W BTR r/m64, r64
    {0x48, 0xFF, "bts", "Ev,Gv", 4, 2},      // REX.W BTS r/m64, r64
    {0x48, 0xFF, "bsf", "Gv,Ev", 4, 2},      // REX.W BSF r64, r/m64
    {0x48, 0xFF, "bsr", "Gv,Ev", 4, 2},      // REX.W BSR r64, r/m64
    
    // 64-bit conditional move instructions
    {0x48, 0xFF, "cmovo", "Gv,Ev", 4, 2},    // REX.W CMOVO r64, r/m64
    {0x48, 0xFF, "cmovno", "Gv,Ev", 4, 2},   // REX.W CMOVNO r64, r/m64
    {0x48, 0xFF, "cmovb", "Gv,Ev", 4, 2},    // REX.W CMOVB r64, r/m64
    {0x48, 0xFF, "cmovnb", "Gv,Ev", 4, 2},   // REX.W CMOVNB r64, r/m64
    {0x48, 0xFF, "cmovz", "Gv,Ev", 4, 2},    // REX.W CMOVZ r64, r/m64
    {0x48, 0xFF, "cmovnz", "Gv,Ev", 4, 2},   // REX.W CMOVNZ r64, r/m64
    
    // 64-bit stack operations
    {0x68, 0xFF, "push", "Iz", 5, 1},        // PUSH imm32 (sign extended to 64-bit)
    {0x6A, 0xFF, "push", "Ib", 2, 1},        // PUSH imm8 (sign extended to 64-bit)
    {0x48, 0xFF, "push", "Ev", 3, 1},        // REX.W PUSH r/m64
    {0x48, 0xFF, "pop", "Ev", 3, 1},         // REX.W POP r/m64
    
    // Call/jump with register/memory (64-bit)
    {0x48, 0xFF, "call", "Ev", 3, 1},        // REX.W CALL r/m64
    {0x48, 0xFF, "jmp", "Ev", 3, 1},         // REX.W JMP r/m64
    
    // 64-bit specific instructions
    {0x48, 0xFF, "movsxd", "Gv,Ed", 4, 2},   // REX.W MOVSXD r64, r/m32
    {0x0F, 0xFF, "syscall", "", 2, 0},       // SYSCALL (0F 05)
    {0x0F, 0xFF, "sysret", "", 2, 0},        // SYSRET (0F 07)
    {0x0F, 0xFF, "swapgs", "", 3, 0},        // SWAPGS (0F 01 F8)
    
    // 64-bit flag operations
    {0x48, 0xFF, "pushfq", "", 2, 0},        // REX.W PUSHF (64-bit)
    {0x48, 0xFF, "popfq", "", 2, 0},         // REX.W POPF (64-bit)
    
    // 64-bit memory addressing variants
    {0x48, 0xFF, "mov", "RAX,Ov", 10, 2},    // REX.W MOV RAX, moffs64
    {0x48, 0xFF, "mov", "Ov,RAX", 10, 2},    // REX.W MOV moffs64, RAX
    
    // 64-bit increment/decrement memory variants
    {0x48, 0xFF, "inc", "Ev", 3, 1},         // REX.W INC r/m64
    {0x48, 0xFF, "dec", "Ev", 3, 1},         // REX.W DEC r/m64
    
    // Additional 64-bit arithmetic with RIP-relative
    {0x48, 0xFF, "add", "Gv,[RIP+Id]", 7, 2}, // REX.W ADD r64, [rip+disp32]
    {0x48, 0xFF, "sub", "Gv,[RIP+Id]", 7, 2}, // REX.W SUB r64, [rip+disp32]
    {0x48, 0xFF, "cmp", "Gv,[RIP+Id]", 7, 2}, // REX.W CMP r64, [rip+disp32]
    {0x48, 0xFF, "and", "Gv,[RIP+Id]", 7, 2}, // REX.W AND r64, [rip+disp32]
    {0x48, 0xFF, "or", "Gv,[RIP+Id]", 7, 2},  // REX.W OR r64, [rip+disp32]
    {0x48, 0xFF, "xor", "Gv,[RIP+Id]", 7, 2}, // REX.W XOR r64, [rip+disp32]
    
    // Sign/zero extension to 64-bit
    {0x48, 0xFF, "movsx", "Gv,Eb", 4, 2},    // REX.W MOVSX r64, r/m8
    {0x48, 0xFF, "movsx", "Gv,Ew", 4, 2},    // REX.W MOVSX r64, r/m16
    {0x48, 0xFF, "movzx", "Gv,Eb", 4, 2},    // REX.W MOVZX r64, r/m8 (zero-extends)
    {0x48, 0xFF, "movzx", "Gv,Ew", 4, 2},    // REX.W MOVZX r64, r/m16 (zero-extends)
    
    // Sentinel
    {0x00, 0x00, NULL, NULL, 0, 0}           // Sentinel
};

const char* x86_long_get_register_name(int reg_num) {
    if (reg_num >= 0 && reg_num < 16) {
        return reg64_names[reg_num];
    }
    return "unknown";
}

x86_long_rex_prefix_t x86_long_parse_rex_prefix(uint8_t byte) {
    x86_long_rex_prefix_t rex;
    rex.present = (byte & 0xF0) == 0x40;
    rex.w = (byte & 0x08) != 0;
    rex.r = (byte & 0x04) != 0;
    rex.x = (byte & 0x02) != 0;
    rex.b = (byte & 0x01) != 0;
    return rex;
}

bool is_canonical_address(uint64_t address) {
    // Check if address is in canonical form (bits 63-48 are all 0 or all 1)
    uint64_t high_bits = address >> 48;
    return (high_bits == 0) || (high_bits == 0xFFFF);
}

int is_long_mode_instruction(uint8_t opcode) {
    switch (opcode) {
        case 0x48: // REX.W prefix or IRETQ
            return 1;
        default:
            return 0;
    }
}

static const instruction_def_t* find_long_instruction(uint8_t opcode) {
    for (int i = 0; x86_long_instructions[i].mnemonic != NULL; i++) {
        if ((opcode & x86_long_instructions[i].mask) == (x86_long_instructions[i].opcode & x86_long_instructions[i].mask)) {
            return &x86_long_instructions[i];
        }
    }
    return NULL;
}

int x86_long_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr) {
    if (max_bytes == 0) return 0;
    
    int offset = 0;
    x86_long_rex_prefix_t rex = {false, false, false, false, false};
    
    // Check for REX prefix
    if ((bytes[offset] & 0xF0) == 0x40) {
        rex = x86_long_parse_rex_prefix(bytes[offset]);
        offset++;
        if (offset >= (int)max_bytes) return 0;
    }
    
    uint8_t opcode = bytes[offset];
    const instruction_def_t *def = find_long_instruction(opcode);
    
    if (!def) {
        // Unknown instruction
        instr->mnemonic = "db";
        instr->operand_count = 1;
        instr->operands[0].type = OP_IMM;
        instr->operands[0].value = opcode;
        instr->operands[0].size = 1;
        instr->length = offset + 1;
        instr->address = address;
        return offset + 1;
    }
    
    instr->mnemonic = def->mnemonic;
    instr->address = address;
    instr->length = offset + 1;
    instr->operand_count = 0;
    
    offset++; // Skip opcode
    
    // Handle immediate operands (64-bit focused)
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
        // 32-bit immediate (sign-extended to 64-bit)
        if (offset + 3 < (int)max_bytes) {
            int32_t imm32 = bytes[offset] | (bytes[offset + 1] << 8) |
                           (bytes[offset + 2] << 16) | (bytes[offset + 3] << 24);
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = (uint64_t)(int64_t)imm32; // Sign extend
            instr->operands[instr->operand_count].size = rex.w ? 8 : 4;
            instr->operand_count++;
            offset += 4;
        }
    } else if (strstr(def->format, "Iq")) {
        // 64-bit immediate
        if (offset + 7 < (int)max_bytes) {
            uint64_t imm64 = bytes[offset] | ((uint64_t)bytes[offset + 1] << 8) |
                            ((uint64_t)bytes[offset + 2] << 16) | ((uint64_t)bytes[offset + 3] << 24) |
                            ((uint64_t)bytes[offset + 4] << 32) | ((uint64_t)bytes[offset + 5] << 40) |
                            ((uint64_t)bytes[offset + 6] << 48) | ((uint64_t)bytes[offset + 7] << 56);
            instr->operands[instr->operand_count].type = OP_IMM;
            instr->operands[instr->operand_count].value = imm64;
            instr->operands[instr->operand_count].size = 8;
            instr->operand_count++;
            offset += 8;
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
    if (strstr(def->format, "RAX") || strstr(def->format, "RCX") || 
        strstr(def->format, "RDX") || strstr(def->format, "RBX") ||
        strstr(def->format, "RSP") || strstr(def->format, "RBP") ||
        strstr(def->format, "RSI") || strstr(def->format, "RDI")) {
        
        int reg_num = (opcode & 0x7) + (rex.b ? 8 : 0);
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = reg_num;
        instr->operands[instr->operand_count].size = rex.w ? 8 : 4;
        instr->operand_count++;
    }
    
    instr->length = offset;
    return offset;
}

void x86_long_print_instruction(const decoded_instruction_t *instr) {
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
                    printf("0x%02X", (unsigned int)instr->operands[i].value);
                } else if (instr->operands[i].size == 2) {
                    printf("0x%04X", (unsigned int)instr->operands[i].value);
                } else if (instr->operands[i].size == 4) {
                    printf("0x%08X", (unsigned int)instr->operands[i].value);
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

int x86_long_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output) {
    if (!instruction || !output || max_output == 0) return -1;
    
    // Handle simple long mode instructions
    if (strcmp(instruction, "nop") == 0) {
        output[0] = 0x90;
        return 1;
    } else if (strcmp(instruction, "ret") == 0) {
        output[0] = 0xC3;
        return 1;
    } else if (strcmp(instruction, "iretq") == 0) {
        if (max_output >= 2) {
            output[0] = 0x48; // REX.W prefix
            output[1] = 0xCF; // IRET
            return 2;
        }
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
const arch_interface_t x86_long_interface = {
    .disassemble = x86_long_disassemble,
    .assemble = x86_long_assemble,
    .print_instruction = x86_long_print_instruction,
    .get_register_name = x86_long_get_register_name
};
