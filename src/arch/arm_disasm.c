#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../include/arch/arm_instructions.h"

// ARM register names
static const char* arm_register_names[] = {
    "r0", "r1", "r2", "r3", "r4", "r5", "r6", "r7",
    "r8", "r9", "r10", "r11", "r12", "sp", "lr", "pc"
};

// ARM condition suffixes
static const char* arm_condition_suffixes[] = {
    "eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc",
    "hi", "ls", "ge", "lt", "gt", "le", "", "nv"
};

// ARM condition codes
static const char* arm_condition_codes[] = {
    "eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc",
    "hi", "ls", "ge", "lt", "gt", "le", "", "nv"
};

// ARM shift types
static const char* arm_shift_types[] = {
    "lsl", "lsr", "asr", "ror"
};

// ARM load/store opcodes
static const char* arm_loadstore_opcodes[] = {
    "str", "ldr", "strb", "ldrb"
};

// ARM multiply opcodes
static const char* arm_multiply_opcodes[] = {
    "mul", "mla", "umull", "umlal", "smull", "smlal"
};

// ARM branch opcodes
static const char* arm_branch_opcodes[] = {
    "b", "bl", "bx", "blx"
};

// ARM instruction opcodes for data processing
static const char* arm_data_proc_opcodes[] = {
    "and", "eor", "sub", "rsb", "add", "adc", "sbc", "rsc",
    "tst", "teq", "cmp", "cmn", "orr", "mov", "bic", "mvn"
};

const char* arm_get_register_name(int reg_num) {
    if (reg_num >= 0 && reg_num < 16) {
        return arm_register_names[reg_num];
    }
    return "unknown";
}

const char* arm_get_condition_suffix(arm_condition_t cond) {
    if (cond >= 0 && cond < 16) {
        return arm_condition_suffixes[cond];
    }
    return "";
}

arm_instruction_type_t arm_get_instruction_type(uint32_t instruction) {
    uint32_t bits_27_25 = (instruction >> 25) & 0x7;
    uint32_t bit_4 = (instruction >> 4) & 0x1;
    uint32_t bit_7 = (instruction >> 7) & 0x1;
    
    if (bits_27_25 == 0x0) {
        if (bit_4 == 0 || (bit_4 == 1 && bit_7 == 0)) {
            return ARM_DATA_PROC;
        } else {
            return ARM_MULTIPLY;
        }
    } else if (bits_27_25 == 0x1) {
        return ARM_DATA_PROC;
    } else if (bits_27_25 == 0x2 || bits_27_25 == 0x3) {
        return ARM_SINGLE_DATA_TRANSFER;
    } else if (bits_27_25 == 0x4) {
        return ARM_BLOCK_DATA_TRANSFER;
    } else if (bits_27_25 == 0x5) {
        return ARM_BRANCH;
    } else if (bits_27_25 == 0x6 || bits_27_25 == 0x7) {
        if ((instruction >> 24) & 0x1) {
            return ARM_SOFTWARE_INTERRUPT;
        } else {
            return ARM_COPROCESSOR;
        }
    }
    
    return ARM_DATA_PROC; // Default
}

int arm_decode_data_processing(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t opcode = (instruction >> 21) & 0xF;
    uint32_t s_bit = (instruction >> 20) & 0x1;
    uint32_t rn = (instruction >> 16) & 0xF;
    uint32_t rd = (instruction >> 12) & 0xF;
    uint32_t immediate = (instruction >> 25) & 0x1;
    
    if (opcode < 16) {
        instr->mnemonic = arm_data_proc_opcodes[opcode];
    } else {
        instr->mnemonic = "unknown";
    }
    
    instr->operand_count = 0;
    
    // Add destination register for most operations
    if (opcode != 8 && opcode != 9 && opcode != 10 && opcode != 11) { // Not TST, TEQ, CMP, CMN
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = rd;
        instr->operands[instr->operand_count].size = 4;
        instr->operand_count++;
    }
    
    // Add first source register for most operations
    if (opcode != 13 && opcode != 15) { // Not MOV, MVN
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = rn;
        instr->operands[instr->operand_count].size = 4;
        instr->operand_count++;
    }
    
    // Add second operand (register or immediate)
    if (immediate) {
        uint32_t imm = instruction & 0xFF;
        uint32_t rotate = (instruction >> 8) & 0xF;
        uint32_t rotated_imm = (imm >> (rotate * 2)) | (imm << (32 - rotate * 2));
        
        instr->operands[instr->operand_count].type = OP_IMM;
        instr->operands[instr->operand_count].value = rotated_imm;
        instr->operands[instr->operand_count].size = 4;
        instr->operand_count++;
    } else {
        uint32_t rm = instruction & 0xF;
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = rm;
        instr->operands[instr->operand_count].size = 4;
        instr->operand_count++;
    }
    
    return 4;
}

int arm_decode_load_store(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t pre_index = (instruction >> 24) & 0x1;
    uint32_t up = (instruction >> 23) & 0x1;
    uint32_t byte = (instruction >> 22) & 0x1;
    uint32_t writeback = (instruction >> 21) & 0x1;
    uint32_t load = (instruction >> 20) & 0x1;
    uint32_t rn = (instruction >> 16) & 0xF;
    uint32_t rd = (instruction >> 12) & 0xF;
    uint32_t immediate = (instruction >> 25) & 0x1;
    
    // Determine instruction mnemonic
    if (load) {
        instr->mnemonic = byte ? "ldrb" : "ldr";
    } else {
        instr->mnemonic = byte ? "strb" : "str";
    }
    
    instr->operand_count = 0;
    
    // Add destination/source register
    instr->operands[instr->operand_count].type = OP_REG;
    instr->operands[instr->operand_count].value = rd;
    instr->operands[instr->operand_count].size = 4;
    instr->operand_count++;
    
    // Add addressing mode
    instr->operands[instr->operand_count].type = OP_MEM;
    instr->operands[instr->operand_count].value = rn;
    instr->operands[instr->operand_count].size = 4;
    instr->operand_count++;
    
    return 4;
}

int arm_decode_multiply(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t accumulate = (instruction >> 21) & 0x1;
    uint32_t set_flags = (instruction >> 20) & 0x1;
    uint32_t rd = (instruction >> 16) & 0xF;
    uint32_t rn = (instruction >> 12) & 0xF;
    uint32_t rs = (instruction >> 8) & 0xF;
    uint32_t rm = instruction & 0xF;
    
    // Determine instruction mnemonic
    if (accumulate) {
        instr->mnemonic = "mla";
    } else {
        instr->mnemonic = "mul";
    }
    
    instr->operand_count = 0;
    
    // Add destination register
    instr->operands[instr->operand_count].type = OP_REG;
    instr->operands[instr->operand_count].value = rd;
    instr->operands[instr->operand_count].size = 4;
    instr->operand_count++;
    
    // Add first source register
    instr->operands[instr->operand_count].type = OP_REG;
    instr->operands[instr->operand_count].value = rm;
    instr->operands[instr->operand_count].size = 4;
    instr->operand_count++;
    
    // Add second source register
    instr->operands[instr->operand_count].type = OP_REG;
    instr->operands[instr->operand_count].value = rs;
    instr->operands[instr->operand_count].size = 4;
    instr->operand_count++;
    
    // Add accumulate register if needed
    if (accumulate) {
        instr->operands[instr->operand_count].type = OP_REG;
        instr->operands[instr->operand_count].value = rn;
        instr->operands[instr->operand_count].size = 4;
        instr->operand_count++;
    }
    
    return 4;
}

int arm_decode_branch(uint32_t instruction, uint64_t address, decoded_instruction_t *instr) {
    uint32_t link = (instruction >> 24) & 0x1;
    int32_t offset = instruction & 0xFFFFFF;
    
    // Sign extend 24-bit offset to 32-bit
    if (offset & 0x800000) {
        offset |= 0xFF000000;
    }
    offset <<= 2; // ARM instructions are word-aligned
    
    if (link) {
        instr->mnemonic = "bl";
    } else {
        instr->mnemonic = "b";
    }
    
    instr->operand_count = 1;
    instr->operands[0].type = OP_REL;
    instr->operands[0].value = address + 8 + offset; // PC is 8 bytes ahead
    instr->operands[0].size = 4;
    
    return 4;
}

int arm_decode_block_data_transfer(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t pre_index = (instruction >> 24) & 0x1;
    uint32_t up = (instruction >> 23) & 0x1;
    uint32_t s_bit = (instruction >> 22) & 0x1;
    uint32_t writeback = (instruction >> 21) & 0x1;
    uint32_t load = (instruction >> 20) & 0x1;
    uint32_t rn = (instruction >> 16) & 0xF;
    uint32_t register_list = instruction & 0xFFFF;
    
    // Determine instruction mnemonic
    if (load) {
        if (pre_index && up) {
            instr->mnemonic = "ldmib";
        } else if (pre_index && !up) {
            instr->mnemonic = "ldmdb";
        } else if (!pre_index && up) {
            instr->mnemonic = "ldmia";
        } else {
            instr->mnemonic = "ldmda";
        }
    } else {
        if (pre_index && up) {
            instr->mnemonic = "stmib";
        } else if (pre_index && !up) {
            instr->mnemonic = "stmdb";
        } else if (!pre_index && up) {
            instr->mnemonic = "stmia";
        } else {
            instr->mnemonic = "stmda";
        }
    }
    
    instr->operand_count = 2;
    
    // Base register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rn;
    instr->operands[0].size = 4;
    
    // Register list
    instr->operands[1].type = OP_IMM;
    instr->operands[1].value = register_list;
    instr->operands[1].size = 4;
    
    return 4;
}

int arm_decode_coprocessor(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t opcode1 = (instruction >> 20) & 0xF;
    uint32_t crn = (instruction >> 16) & 0xF;
    uint32_t crd = (instruction >> 12) & 0xF;
    uint32_t cp_num = (instruction >> 8) & 0xF;
    uint32_t opcode2 = (instruction >> 5) & 0x7;
    uint32_t crm = instruction & 0xF;
    
    // Coprocessor data operations
    if ((instruction & 0x0F000000) == 0x0E000000) {
        instr->mnemonic = "cdp";
    } else if ((instruction & 0x0F100000) == 0x0C000000) {
        // Coprocessor load/store
        uint32_t load = (instruction >> 20) & 0x1;
        instr->mnemonic = load ? "ldc" : "stc";
    } else if ((instruction & 0x0F100000) == 0x0E000000) {
        // Coprocessor register transfer
        uint32_t load = (instruction >> 20) & 0x1;
        instr->mnemonic = load ? "mrc" : "mcr";
    } else {
        instr->mnemonic = "cp_unknown";
    }
    
    instr->operand_count = 3;
    
    // Coprocessor number
    instr->operands[0].type = OP_IMM;
    instr->operands[0].value = cp_num;
    instr->operands[0].size = 1;
    
    // Coprocessor register
    instr->operands[1].type = OP_REG;
    instr->operands[1].value = crd;
    instr->operands[1].size = 4;
    
    // Additional operand
    instr->operands[2].type = OP_REG;
    instr->operands[2].value = crn;
    instr->operands[2].size = 4;
    
    return 4;
}

int arm_decode_halfword_transfer(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t pre_index = (instruction >> 24) & 0x1;
    uint32_t up = (instruction >> 23) & 0x1;
    uint32_t immediate = (instruction >> 22) & 0x1;
    uint32_t writeback = (instruction >> 21) & 0x1;
    uint32_t load = (instruction >> 20) & 0x1;
    uint32_t rn = (instruction >> 16) & 0xF;
    uint32_t rd = (instruction >> 12) & 0xF;
    uint32_t sh = (instruction >> 5) & 0x3;
    
    // Determine instruction mnemonic
    if (load) {
        if (sh == 1) {
            instr->mnemonic = "ldrh";      // Load halfword
        } else if (sh == 2) {
            instr->mnemonic = "ldrsb";     // Load signed byte
        } else if (sh == 3) {
            instr->mnemonic = "ldrsh";     // Load signed halfword
        } else {
            instr->mnemonic = "ldr_unknown";
        }
    } else {
        if (sh == 1) {
            instr->mnemonic = "strh";      // Store halfword
        } else {
            instr->mnemonic = "str_unknown";
        }
    }
    
    instr->operand_count = 2;
    
    // Destination/source register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rd;
    instr->operands[0].size = 4;
    
    // Memory operand
    instr->operands[1].type = OP_MEM;
    instr->operands[1].value = rn;
    instr->operands[1].size = 4;
    
    return 4;
}

int arm_decode_long_multiply(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t signed_op = (instruction >> 22) & 0x1;
    uint32_t accumulate = (instruction >> 21) & 0x1;
    uint32_t s_bit = (instruction >> 20) & 0x1;
    uint32_t rdhi = (instruction >> 16) & 0xF;
    uint32_t rdlo = (instruction >> 12) & 0xF;
    uint32_t rs = (instruction >> 8) & 0xF;
    uint32_t rm = instruction & 0xF;
    
    // Determine instruction mnemonic
    if (signed_op) {
        if (accumulate) {
            instr->mnemonic = "smlal";     // Signed multiply accumulate long
        } else {
            instr->mnemonic = "smull";     // Signed multiply long
        }
    } else {
        if (accumulate) {
            instr->mnemonic = "umlal";     // Unsigned multiply accumulate long
        } else {
            instr->mnemonic = "umull";     // Unsigned multiply long
        }
    }
    
    instr->operand_count = 4;
    
    // Destination registers (64-bit result)
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rdlo;
    instr->operands[0].size = 4;
    
    instr->operands[1].type = OP_REG;
    instr->operands[1].value = rdhi;
    instr->operands[1].size = 4;
    
    // Source registers
    instr->operands[2].type = OP_REG;
    instr->operands[2].value = rm;
    instr->operands[2].size = 4;
    
    instr->operands[3].type = OP_REG;
    instr->operands[3].value = rs;
    instr->operands[3].size = 4;
    
    return 4;
}

int arm_decode_branch_exchange(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t link = (instruction >> 5) & 0x1;
    uint32_t rn = instruction & 0xF;
    
    if (link) {
        instr->mnemonic = "blx";           // Branch with link and exchange
    } else {
        instr->mnemonic = "bx";            // Branch and exchange
    }
    
    instr->operand_count = 1;
    
    // Target register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rn;
    instr->operands[0].size = 4;
    
    return 4;
}

int arm_decode_single_data_swap(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t byte = (instruction >> 22) & 0x1;
    uint32_t rn = (instruction >> 16) & 0xF;
    uint32_t rd = (instruction >> 12) & 0xF;
    uint32_t rm = instruction & 0xF;
    
    if (byte) {
        instr->mnemonic = "swpb";          // Swap byte
    } else {
        instr->mnemonic = "swp";           // Swap word
    }
    
    instr->operand_count = 3;
    
    // Destination register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rd;
    instr->operands[0].size = 4;
    
    // Source register
    instr->operands[1].type = OP_REG;
    instr->operands[1].value = rm;
    instr->operands[1].size = 4;
    
    // Memory operand
    instr->operands[2].type = OP_MEM;
    instr->operands[2].value = rn;
    instr->operands[2].size = 4;
    
    return 4;
}

int arm_decode_status_register(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t immediate = (instruction >> 25) & 0x1;
    uint32_t psr = (instruction >> 22) & 0x1;
    uint32_t to_status = (instruction >> 21) & 0x1;
    uint32_t rd = (instruction >> 12) & 0xF;
    
    if (to_status) {
        instr->mnemonic = "msr";           // Move to status register
    } else {
        instr->mnemonic = "mrs";           // Move from status register
    }
    
    instr->operand_count = 2;
    
    if (to_status) {
        // MSR: destination is status register
        instr->operands[0].type = OP_REG;
        instr->operands[0].value = psr ? 16 : 15; // SPSR or CPSR
        instr->operands[0].size = 4;
        
        // Source is register or immediate
        instr->operands[1].type = OP_REG;
        instr->operands[1].value = rd;
        instr->operands[1].size = 4;
    } else {
        // MRS: destination is general register
        instr->operands[0].type = OP_REG;
        instr->operands[0].value = rd;
        instr->operands[0].size = 4;
        
        // Source is status register
        instr->operands[1].type = OP_REG;
        instr->operands[1].value = psr ? 16 : 15; // SPSR or CPSR
        instr->operands[1].size = 4;
    }
    
    return 4;
}

int arm_decode_software_interrupt(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t imm24 = instruction & 0xFFFFFF;
    
    instr->mnemonic = "swi";
    instr->operand_count = 1;
    
    // Immediate value
    instr->operands[0].type = OP_IMM;
    instr->operands[0].value = imm24;
    instr->operands[0].size = 4;
    
    return 4;
}

int arm_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr) {
    if (max_bytes < 4) return 0;
    
    // ARM instructions are little-endian 32-bit words
    uint32_t instruction = bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24);
    
    instr->address = address;
    instr->length = 4;
    instr->operand_count = 0;
    
    // Extract condition code
    arm_condition_t condition = (instruction >> 28) & 0xF;
    
    // Determine instruction type and decode
    arm_instruction_type_t type = arm_get_instruction_type(instruction);
    
    switch (type) {
        case ARM_DATA_PROC:
            arm_decode_data_processing(instruction, instr);
            break;
        case ARM_BRANCH:
            arm_decode_branch(instruction, address, instr);
            break;
        case ARM_SINGLE_DATA_TRANSFER:
            arm_decode_load_store(instruction, instr);
            break;
        case ARM_SOFTWARE_INTERRUPT:
            instr->mnemonic = "swi";
            instr->operand_count = 1;
            instr->operands[0].type = OP_IMM;
            instr->operands[0].value = instruction & 0xFFFFFF;
            instr->operands[0].size = 4;
            break;
        default:
            instr->mnemonic = "dcd";
            instr->operand_count = 1;
            instr->operands[0].type = OP_IMM;
            instr->operands[0].value = instruction;
            instr->operands[0].size = 4;
            break;
    }
    
    return 4;
}

void arm_print_instruction(const decoded_instruction_t *instr) {
    printf("%s", instr->mnemonic);
    
    for (int i = 0; i < instr->operand_count; i++) {
        if (i == 0) printf(" ");
        else printf(", ");
        
        switch (instr->operands[i].type) {
            case OP_REG:
                printf("%s", arm_get_register_name(instr->operands[i].value));
                break;
            case OP_IMM:
                printf("#0x%X", instr->operands[i].value);
                break;
            case OP_REL:
                printf("0x%08lX", (unsigned long)instr->operands[i].value);
                break;
            case OP_MEM:
                printf("[%s]", arm_get_register_name(instr->operands[i].value));
                break;
            default:
                printf("?");
                break;
        }
    }
}

int arm_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output) {
    // Simplified assembler for ARM
    if (!instruction || !output || max_output < 4) return -1;
    
    // Handle simple cases
    if (strcmp(instruction, "nop") == 0) {
        // NOP is MOV r0, r0 in ARM
        uint32_t nop_instr = 0xE1A00000; // MOV r0, r0 (condition AL)
        output[0] = nop_instr & 0xFF;
        output[1] = (nop_instr >> 8) & 0xFF;
        output[2] = (nop_instr >> 16) & 0xFF;
        output[3] = (nop_instr >> 24) & 0xFF;
        return 4;
    }
    
    return -1; // Not implemented
}

// Architecture interface
const arch_interface_t arm_interface = {
    .disassemble = arm_disassemble,
    .assemble = arm_assemble,
    .print_instruction = arm_print_instruction,
    .get_register_name = arm_get_register_name
};
