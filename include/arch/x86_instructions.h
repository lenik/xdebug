#ifndef X86_INSTRUCTIONS_H
#define X86_INSTRUCTIONS_H

#include "arch_common.h"

// x86 Register definitions
typedef enum {
    REG_AL, REG_CL, REG_DL, REG_BL, REG_AH, REG_CH, REG_DH, REG_BH,
    REG_AX, REG_CX, REG_DX, REG_BX, REG_SP, REG_BP, REG_SI, REG_DI,
    REG_EAX, REG_ECX, REG_EDX, REG_EBX, REG_ESP, REG_EBP, REG_ESI, REG_EDI,
    REG_ES, REG_CS, REG_SS, REG_DS, REG_FS, REG_GS
} x86_register_t;

// x86 instruction prefixes
#define PREFIX_LOCK     0xF0
#define PREFIX_REPNE    0xF2
#define PREFIX_REP      0xF3
#define PREFIX_CS       0x2E
#define PREFIX_SS       0x36
#define PREFIX_DS       0x3E
#define PREFIX_ES       0x26
#define PREFIX_FS       0x64
#define PREFIX_GS       0x65
#define PREFIX_OPSIZE   0x66
#define PREFIX_ADSIZE   0x67

// ModR/M byte parsing
typedef struct {
    uint8_t mod;
    uint8_t reg;
    uint8_t rm;
} modrm_t;

// SIB byte parsing
typedef struct {
    uint8_t scale;
    uint8_t index;
    uint8_t base;
} sib_t;

// x86-specific functions
int x86_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
int x86_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
void x86_print_instruction(const decoded_instruction_t *instr);
const char* x86_get_register_name(int reg_num);

// Helper functions
modrm_t parse_modrm(uint8_t byte);
sib_t parse_sib(uint8_t byte);
int decode_modrm_operand(uint8_t *bytes, size_t max_bytes, int *offset, modrm_t modrm, 
                        bool is_16bit, operand_t *operand);

#endif // X86_INSTRUCTIONS_H
