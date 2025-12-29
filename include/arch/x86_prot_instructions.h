#ifndef X86_PROT_INSTRUCTIONS_H
#define X86_PROT_INSTRUCTIONS_H

#include "arch_common.h"

// x86 Protected Mode (32-bit) specific definitions
typedef enum {
    PROT_REG32_EAX, PROT_REG32_ECX, PROT_REG32_EDX, PROT_REG32_EBX, 
    PROT_REG32_ESP, PROT_REG32_EBP, PROT_REG32_ESI, PROT_REG32_EDI,
    PROT_REG16_AX, PROT_REG16_CX, PROT_REG16_DX, PROT_REG16_BX, 
    PROT_REG16_SP, PROT_REG16_BP, PROT_REG16_SI, PROT_REG16_DI,
    PROT_REG8_AL, PROT_REG8_CL, PROT_REG8_DL, PROT_REG8_BL, 
    PROT_REG8_AH, PROT_REG8_CH, PROT_REG8_DH, PROT_REG8_BH,
    PROT_SEG_ES, PROT_SEG_CS, PROT_SEG_SS, PROT_SEG_DS, PROT_SEG_FS, PROT_SEG_GS
} x86_prot_register_t;

// Protected mode addressing characteristics
#define PROT_MODE_MAX_ADDR     0xFFFFFFFF  // 4GB address space
#define PROT_MODE_SEGMENT_SIZE 0xFFFFFFFF  // Flat memory model

// Protected mode specific functions
int x86_prot_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
int x86_prot_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
void x86_prot_print_instruction(const decoded_instruction_t *instr);
const char* x86_prot_get_register_name(int reg_num);

// Protected mode specific helpers
int is_prot_mode_instruction(uint8_t opcode);
int decode_prot_mode_operand(uint8_t *bytes, size_t max_bytes, int *offset, 
                             uint8_t modrm, operand_t *operand);

// External interface declaration
extern const arch_interface_t x86_prot_interface;

#endif // X86_PROT_INSTRUCTIONS_H
