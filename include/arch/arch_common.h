#ifndef ARCH_COMMON_H
#define ARCH_COMMON_H

#include <stdint.h>
#include <stdbool.h>
#include "../xdebug.h"

// Common instruction structure
typedef struct {
    uint32_t opcode;
    uint32_t mask;
    const char *mnemonic;
    const char *format;
    int length;
    int operand_count;
} instruction_def_t;

// Operand types
typedef enum {
    OP_NONE,
    OP_REG,      // Register
    OP_IMM,      // Immediate value
    OP_MEM,      // Memory address
    OP_REL,      // Relative address
    OP_ABS       // Absolute address
} operand_type_t;

// Operand structure
typedef struct {
    operand_type_t type;
    uint32_t value;
    int size;    // Size in bytes
} operand_t;

// Decoded instruction
typedef struct {
    const char *mnemonic;
    operand_t operands[4];
    int operand_count;
    int length;
    uint64_t address;
} decoded_instruction_t;

// Architecture-specific function pointers
typedef struct {
    int (*disassemble)(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);
    int (*assemble)(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);
    void (*print_instruction)(const decoded_instruction_t *instr);
    const char* (*get_register_name)(int reg_num);
} arch_interface_t;

// Architecture interfaces
extern const arch_interface_t x86_interface;
extern const arch_interface_t x86_64_interface;
extern const arch_interface_t arm_interface;
extern const arch_interface_t arm64_interface;

// Common utility functions
const arch_interface_t* get_arch_interface(arch_type_t arch);
void print_instruction_bytes(uint8_t *bytes, int length, uint64_t address);
void print_decoded_instruction(const decoded_instruction_t *instr);

#endif // ARCH_COMMON_H
