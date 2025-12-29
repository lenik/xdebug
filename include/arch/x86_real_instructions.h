#ifndef X86_REAL_INSTRUCTIONS_H
#define X86_REAL_INSTRUCTIONS_H

#include "arch_common.h"

// x86 Real Mode (16-bit) specific definitions
typedef enum {
    REG16_AX, REG16_CX, REG16_DX, REG16_BX, REG16_SP, REG16_BP, REG16_SI, REG16_DI,
    REG8_AL, REG8_CL, REG8_DL, REG8_BL, REG8_AH, REG8_CH, REG8_DH, REG8_BH,
    SEG_ES, SEG_CS, SEG_SS, SEG_DS
} x86_real_register_t;

// Real mode addressing characteristics
#define REAL_MODE_SEGMENT_SIZE 0x10000  // 64KB segments
#define REAL_MODE_MAX_ADDR     0xFFFFF  // 1MB address space

// Real mode specific functions
int x86_real_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
int x86_real_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
void x86_real_print_instruction(const decoded_instruction_t *instr);
const char* x86_real_get_register_name(int reg_num);

// Real mode specific helpers
uint32_t real_mode_linear_address(uint16_t segment, uint16_t offset);
void real_mode_parse_address(uint32_t linear, uint16_t *segment, uint16_t *offset);
int is_real_mode_instruction(uint8_t opcode);

// External interface declaration
extern const arch_interface_t x86_real_interface;

#endif // X86_REAL_INSTRUCTIONS_H
