#ifndef X86_64_INSTRUCTIONS_H
#define X86_64_INSTRUCTIONS_H

#include "arch_common.h"

// x86_64 Register definitions (extends x86)
typedef enum {
    // 8-bit registers
    REG64_AL, REG64_CL, REG64_DL, REG64_BL, REG64_AH, REG64_CH, REG64_DH, REG64_BH,
    REG64_R8L, REG64_R9L, REG64_R10L, REG64_R11L, REG64_R12L, REG64_R13L, REG64_R14L, REG64_R15L,
    
    // 16-bit registers
    REG64_AX, REG64_CX, REG64_DX, REG64_BX, REG64_SP, REG64_BP, REG64_SI, REG64_DI,
    REG64_R8W, REG64_R9W, REG64_R10W, REG64_R11W, REG64_R12W, REG64_R13W, REG64_R14W, REG64_R15W,
    
    // 32-bit registers
    REG64_EAX, REG64_ECX, REG64_EDX, REG64_EBX, REG64_ESP, REG64_EBP, REG64_ESI, REG64_EDI,
    REG64_R8D, REG64_R9D, REG64_R10D, REG64_R11D, REG64_R12D, REG64_R13D, REG64_R14D, REG64_R15D,
    
    // 64-bit registers
    REG64_RAX, REG64_RCX, REG64_RDX, REG64_RBX, REG64_RSP, REG64_RBP, REG64_RSI, REG64_RDI,
    REG64_R8, REG64_R9, REG64_R10, REG64_R11, REG64_R12, REG64_R13, REG64_R14, REG64_R15
} x86_64_register_t;

// x86_64 instruction prefixes (extends x86)
#define PREFIX_REX_BASE 0x40
#define PREFIX_REX_W    0x48  // 64-bit operand size
#define PREFIX_REX_R    0x44  // Extension of ModR/M reg field
#define PREFIX_REX_X    0x42  // Extension of SIB index field
#define PREFIX_REX_B    0x41  // Extension of ModR/M r/m field

// REX prefix structure
typedef struct {
    bool present;
    bool w;  // 64-bit operand size
    bool r;  // Extension of ModR/M reg field
    bool x;  // Extension of SIB index field
    bool b;  // Extension of ModR/M r/m field
} rex_prefix_t;

// x86_64-specific functions
int x86_64_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
int x86_64_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
void x86_64_print_instruction(const decoded_instruction_t *instr);
const char* x86_64_get_register_name(int reg_num);

// Helper functions
rex_prefix_t parse_rex_prefix(uint8_t byte);
int x86_64_decode_with_rex(uint8_t *bytes, size_t max_bytes, uint64_t address, 
                          rex_prefix_t rex, decoded_instruction_t *instr);

#endif // X86_64_INSTRUCTIONS_H
