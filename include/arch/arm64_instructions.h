#ifndef ARM64_INSTRUCTIONS_H
#define ARM64_INSTRUCTIONS_H

#include "arch_common.h"

// ARM64 Register definitions
typedef enum {
    ARM64_X0, ARM64_X1, ARM64_X2, ARM64_X3, ARM64_X4, ARM64_X5, ARM64_X6, ARM64_X7,
    ARM64_X8, ARM64_X9, ARM64_X10, ARM64_X11, ARM64_X12, ARM64_X13, ARM64_X14, ARM64_X15,
    ARM64_X16, ARM64_X17, ARM64_X18, ARM64_X19, ARM64_X20, ARM64_X21, ARM64_X22, ARM64_X23,
    ARM64_X24, ARM64_X25, ARM64_X26, ARM64_X27, ARM64_X28, ARM64_X29, ARM64_X30, ARM64_SP
} arm64_register_t;

// ARM64 instruction classes
typedef enum {
    ARM64_DATA_PROC_IMM,
    ARM64_BRANCH_EXCEPTION,
    ARM64_LOAD_STORE,
    ARM64_DATA_PROC_REG,
    ARM64_DATA_PROC_SIMD
} arm64_instruction_class_t;

// ARM64-specific functions
int arm64_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
int arm64_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
void arm64_print_instruction(const decoded_instruction_t *instr);
const char* arm64_get_register_name(int reg_num);

// Helper functions
arm64_instruction_class_t arm64_get_instruction_class(uint32_t instruction);
int arm64_decode_data_proc_imm(uint32_t instruction, decoded_instruction_t *instr);
int arm64_decode_branch(uint32_t instruction, uint64_t address, decoded_instruction_t *instr);
int arm64_decode_load_store(uint32_t instruction, decoded_instruction_t *instr);
int arm64_decode_data_proc_reg(uint32_t instruction, decoded_instruction_t *instr);

#endif // ARM64_INSTRUCTIONS_H
