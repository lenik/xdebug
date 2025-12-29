#ifndef ARM_INSTRUCTIONS_H
#define ARM_INSTRUCTIONS_H

#include "arch_common.h"

// ARM Register definitions
typedef enum {
    ARM_R0, ARM_R1, ARM_R2, ARM_R3, ARM_R4, ARM_R5, ARM_R6, ARM_R7,
    ARM_R8, ARM_R9, ARM_R10, ARM_R11, ARM_R12, ARM_SP, ARM_LR, ARM_PC
} arm_register_t;

// ARM Condition codes
typedef enum {
    COND_EQ = 0x0, COND_NE = 0x1, COND_CS = 0x2, COND_CC = 0x3,
    COND_MI = 0x4, COND_PL = 0x5, COND_VS = 0x6, COND_VC = 0x7,
    COND_HI = 0x8, COND_LS = 0x9, COND_GE = 0xA, COND_LT = 0xB,
    COND_GT = 0xC, COND_LE = 0xD, COND_AL = 0xE, COND_NV = 0xF
} arm_condition_t;

// ARM instruction types
typedef enum {
    ARM_DATA_PROC,
    ARM_MULTIPLY,
    ARM_SINGLE_DATA_TRANSFER,
    ARM_BLOCK_DATA_TRANSFER,
    ARM_BRANCH,
    ARM_COPROCESSOR,
    ARM_SOFTWARE_INTERRUPT
} arm_instruction_type_t;

// ARM-specific functions
int arm_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
int arm_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
void arm_print_instruction(const decoded_instruction_t *instr);
const char* arm_get_register_name(int reg_num);

// Helper functions
arm_instruction_type_t arm_get_instruction_type(uint32_t instruction);
const char* arm_get_condition_suffix(arm_condition_t cond);
int arm_decode_data_processing(uint32_t instruction, decoded_instruction_t *instr);
int arm_decode_branch(uint32_t instruction, uint64_t address, decoded_instruction_t *instr);
int arm_decode_load_store(uint32_t instruction, decoded_instruction_t *instr);

#endif // ARM_INSTRUCTIONS_H
