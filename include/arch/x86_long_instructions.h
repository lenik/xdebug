#ifndef X86_LONG_INSTRUCTIONS_H
#define X86_LONG_INSTRUCTIONS_H

#include "arch_common.h"

// x86 Long Mode (64-bit) specific definitions
typedef enum {
    LONG_REG64_RAX, LONG_REG64_RCX, LONG_REG64_RDX, LONG_REG64_RBX, 
    LONG_REG64_RSP, LONG_REG64_RBP, LONG_REG64_RSI, LONG_REG64_RDI,
    LONG_REG64_R8, LONG_REG64_R9, LONG_REG64_R10, LONG_REG64_R11, 
    LONG_REG64_R12, LONG_REG64_R13, LONG_REG64_R14, LONG_REG64_R15,
    LONG_REG32_EAX, LONG_REG32_ECX, LONG_REG32_EDX, LONG_REG32_EBX, 
    LONG_REG32_ESP, LONG_REG32_EBP, LONG_REG32_ESI, LONG_REG32_EDI,
    LONG_REG32_R8D, LONG_REG32_R9D, LONG_REG32_R10D, LONG_REG32_R11D, 
    LONG_REG32_R12D, LONG_REG32_R13D, LONG_REG32_R14D, LONG_REG32_R15D,
    LONG_REG16_AX, LONG_REG16_CX, LONG_REG16_DX, LONG_REG16_BX, 
    LONG_REG16_SP, LONG_REG16_BP, LONG_REG16_SI, LONG_REG16_DI,
    LONG_REG16_R8W, LONG_REG16_R9W, LONG_REG16_R10W, LONG_REG16_R11W, 
    LONG_REG16_R12W, LONG_REG16_R13W, LONG_REG16_R14W, LONG_REG16_R15W,
    LONG_REG8_AL, LONG_REG8_CL, LONG_REG8_DL, LONG_REG8_BL, 
    LONG_REG8_AH, LONG_REG8_CH, LONG_REG8_DH, LONG_REG8_BH,
    LONG_REG8_R8B, LONG_REG8_R9B, LONG_REG8_R10B, LONG_REG8_R11B, 
    LONG_REG8_R12B, LONG_REG8_R13B, LONG_REG8_R14B, LONG_REG8_R15B
} x86_long_register_t;

// Long mode addressing characteristics
#define LONG_MODE_MAX_ADDR     0xFFFFFFFFFFFFFFFFULL  // 64-bit address space
#define LONG_MODE_CANONICAL_HIGH 0xFFFF800000000000ULL // Canonical high addresses

// REX prefix definitions for long mode
#define REX_PREFIX_BASE 0x40
#define REX_W           0x08  // 64-bit operand size
#define REX_R           0x04  // Extension of ModR/M reg field
#define REX_X           0x02  // Extension of SIB index field
#define REX_B           0x01  // Extension of ModR/M r/m field

// Forward declaration to avoid circular includes
typedef struct {
    bool present;
    bool w;  // 64-bit operand size
    bool r;  // Extension of ModR/M reg field
    bool x;  // Extension of SIB index field
    bool b;  // Extension of ModR/M r/m field
} x86_long_rex_prefix_t;

// Long mode specific functions
int x86_long_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
int x86_long_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
void x86_long_print_instruction(const decoded_instruction_t *instr);
const char* x86_long_get_register_name(int reg_num);

// Long mode specific helpers
x86_long_rex_prefix_t x86_long_parse_rex_prefix(uint8_t byte);
int is_long_mode_instruction(uint8_t opcode);
int decode_long_mode_operand(uint8_t *bytes, size_t max_bytes, int *offset, 
                             uint8_t modrm, x86_long_rex_prefix_t rex, operand_t *operand);
bool is_canonical_address(uint64_t address);

// External interface declaration
extern const arch_interface_t x86_long_interface;

#endif // X86_LONG_INSTRUCTIONS_H
