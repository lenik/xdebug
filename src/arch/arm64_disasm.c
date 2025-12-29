#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../../include/arch/arm64_instructions.h"

// ARM64 register names
static const char* arm64_x_registers[] = {
    "x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7",
    "x8", "x9", "x10", "x11", "x12", "x13", "x14", "x15",
    "x16", "x17", "x18", "x19", "x20", "x21", "x22", "x23",
    "x24", "x25", "x26", "x27", "x28", "x29", "x30", "xzr"
};

static const char* arm64_w_registers[] = {
    "w0", "w1", "w2", "w3", "w4", "w5", "w6", "w7",
    "w8", "w9", "w10", "w11", "w12", "w13", "w14", "w15",
    "w16", "w17", "w18", "w19", "w20", "w21", "w22", "w23",
    "w24", "w25", "w26", "w27", "w28", "w29", "w30", "wzr"
};

// ARM64 SIMD/FP register names
static const char* arm64_v_registers[] = {
    "v0", "v1", "v2", "v3", "v4", "v5", "v6", "v7",
    "v8", "v9", "v10", "v11", "v12", "v13", "v14", "v15",
    "v16", "v17", "v18", "v19", "v20", "v21", "v22", "v23",
    "v24", "v25", "v26", "v27", "v28", "v29", "v30", "v31"
};

static const char* arm64_d_registers[] = {
    "d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7",
    "d8", "d9", "d10", "d11", "d12", "d13", "d14", "d15",
    "d16", "d17", "d18", "d19", "d20", "d21", "d22", "d23",
    "d24", "d25", "d26", "d27", "d28", "d29", "d30", "d31"
};

static const char* arm64_s_registers[] = {
    "s0", "s1", "s2", "s3", "s4", "s5", "s6", "s7",
    "s8", "s9", "s10", "s11", "s12", "s13", "s14", "s15",
    "s16", "s17", "s18", "s19", "s20", "s21", "s22", "s23",
    "s24", "s25", "s26", "s27", "s28", "s29", "s30", "s31"
};

// ARM64 condition codes
static const char* arm64_condition_codes[] = {
    "eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc",
    "hi", "ls", "ge", "lt", "gt", "le", "al", "nv"
};

// ARM64 shift types
static const char* arm64_shift_types[] = {
    "lsl", "lsr", "asr", "ror"
};

// ARM64 data processing opcodes
static const char* arm64_data_proc_opcodes[] = {
    "and", "orr", "eor", "ands", "add", "adds", "sub", "subs",
    "cmp", "cmn", "tst", "mov", "mvn", "neg", "negs"
};

// ARM64 load/store opcodes
static const char* arm64_loadstore_opcodes[] = {
    "ldr", "str", "ldrb", "strb", "ldrh", "strh", "ldrsb", "ldrsh", "ldrsw"
};

// ARM64 SIMD opcodes
static const char* arm64_simd_opcodes[] = {
    "add", "sub", "mul", "mla", "mls", "fmul", "fadd", "fsub", "fdiv"
};

const char* arm64_get_register_name(int reg_num) {
    if (reg_num >= 0 && reg_num < 32) {
        return arm64_x_registers[reg_num];
    }
    return "unknown";
}

arm64_instruction_class_t arm64_get_instruction_class(uint32_t instruction) {
    uint32_t op0 = (instruction >> 25) & 0xF;
    
    if ((op0 & 0x8) == 0) {
        return ARM64_DATA_PROC_IMM;
    } else if ((op0 & 0xC) == 0x8) {
        return ARM64_BRANCH_EXCEPTION;
    } else if ((op0 & 0xE) == 0xC) {
        return ARM64_LOAD_STORE;
    } else if ((op0 & 0xE) == 0xE) {
        return ARM64_DATA_PROC_REG;
    }
    
    return ARM64_DATA_PROC_IMM; // Default
}

int arm64_decode_data_proc_imm(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t sf = (instruction >> 31) & 0x1;
    uint32_t opc = (instruction >> 29) & 0x3;
    uint32_t sh = (instruction >> 22) & 0x1;
    uint32_t imm12 = (instruction >> 10) & 0xFFF;
    uint32_t rn = (instruction >> 5) & 0x1F;
    uint32_t rd = instruction & 0x1F;
    
    // Determine operation
    if (opc == 0) {
        instr->mnemonic = "add";
    } else if (opc == 2) {
        instr->mnemonic = "sub";
    } else {
        instr->mnemonic = "unknown";
    }
    
    instr->operand_count = 3;
    
    // Destination register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rd;
    instr->operands[0].size = sf ? 8 : 4;
    
    // Source register
    instr->operands[1].type = OP_REG;
    instr->operands[1].value = rn;
    instr->operands[1].size = sf ? 8 : 4;
    
    // Immediate value
    instr->operands[2].type = OP_IMM;
    instr->operands[2].value = sh ? (imm12 << 12) : imm12;
    instr->operands[2].size = 4;
    
    return 4;
}

int arm64_decode_branch(uint32_t instruction, uint64_t address, decoded_instruction_t *instr) {
    uint32_t op = (instruction >> 30) & 0x1;
    
    if ((instruction & 0xFC000000) == 0x14000000) {
        // Unconditional branch immediate
        instr->mnemonic = op ? "bl" : "b";
        
        int32_t imm26 = instruction & 0x3FFFFFF;
        if (imm26 & 0x2000000) {
            imm26 |= 0xFC000000; // Sign extend
        }
        imm26 <<= 2;
        
        instr->operand_count = 1;
        instr->operands[0].type = OP_REL;
        instr->operands[0].value = address + imm26;
        instr->operands[0].size = 8;
    } else if ((instruction & 0xFF000010) == 0x54000000) {
        // Conditional branch
        uint32_t cond = instruction & 0xF;
        uint32_t imm19 = (instruction >> 5) & 0x7FFFF;
        
        static const char* conditions[] = {
            "eq", "ne", "cs", "cc", "mi", "pl", "vs", "vc",
            "hi", "ls", "ge", "lt", "gt", "le", "al", "nv"
        };
        
        instr->mnemonic = "b";
        // Would need to append condition suffix in full implementation
        
        if (imm19 & 0x40000) {
            imm19 |= 0xFFF80000; // Sign extend
        }
        imm19 <<= 2;
        
        instr->operand_count = 1;
        instr->operands[0].type = OP_REL;
        instr->operands[0].value = address + imm19;
        instr->operands[0].size = 8;
    } else {
        instr->mnemonic = "unknown";
        instr->operand_count = 0;
    }
    
    return 4;
}

int arm64_decode_load_store(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t size = (instruction >> 30) & 0x3;
    uint32_t opc = (instruction >> 22) & 0x3;
    uint32_t rn = (instruction >> 5) & 0x1F;
    uint32_t rt = instruction & 0x1F;
    
    // Simplified load/store decoding
    if (opc & 0x1) {
        instr->mnemonic = "ldr";
    } else {
        instr->mnemonic = "str";
    }
    
    instr->operand_count = 2;
    
    // Register operand
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rt;
    instr->operands[0].size = (size == 3) ? 8 : 4;
    
    // Memory operand (simplified)
    instr->operands[1].type = OP_MEM;
    instr->operands[1].value = rn;
    instr->operands[1].size = 8; // Address size
    
    return 4;
}

int arm64_decode_simd_fp(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t q = (instruction >> 30) & 0x1;
    uint32_t u = (instruction >> 29) & 0x1;
    uint32_t size = (instruction >> 22) & 0x3;
    uint32_t opcode = (instruction >> 11) & 0x1F;
    uint32_t rm = (instruction >> 16) & 0x1F;
    uint32_t rn = (instruction >> 5) & 0x1F;
    uint32_t rd = instruction & 0x1F;
    
    // SIMD vector operations
    if ((instruction & 0x9F200400) == 0x0E200400) {
        // Vector ADD
        instr->mnemonic = "add";
    } else if ((instruction & 0x9F200400) == 0x2E200400) {
        // Vector SUB  
        instr->mnemonic = "sub";
    } else if ((instruction & 0x9F200400) == 0x0E209C00) {
        // Vector MUL
        instr->mnemonic = "mul";
    } else if ((instruction & 0x9F200400) == 0x2F000400) {
        // Floating-point ADD
        instr->mnemonic = "fadd";
    } else if ((instruction & 0x9F200400) == 0x2F200400) {
        // Floating-point SUB
        instr->mnemonic = "fsub";
    } else if ((instruction & 0x9F200400) == 0x2F000C00) {
        // Floating-point MUL
        instr->mnemonic = "fmul";
    } else {
        instr->mnemonic = "simd_unknown";
    }
    
    instr->operand_count = 3;
    
    // Vector registers with element size
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rd;
    instr->operands[0].size = q ? 16 : 8; // 128-bit or 64-bit vector
    
    instr->operands[1].type = OP_REG;
    instr->operands[1].value = rn;
    instr->operands[1].size = q ? 16 : 8;
    
    instr->operands[2].type = OP_REG;
    instr->operands[2].value = rm;
    instr->operands[2].size = q ? 16 : 8;
    
    return 4;
}

int arm64_decode_data_proc_reg(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t sf = (instruction >> 31) & 0x1;
    uint32_t opc = (instruction >> 29) & 0x3;
    uint32_t shift = (instruction >> 22) & 0x3;
    uint32_t rm = (instruction >> 16) & 0x1F;
    uint32_t imm6 = (instruction >> 10) & 0x3F;
    uint32_t rn = (instruction >> 5) & 0x1F;
    uint32_t rd = instruction & 0x1F;
    
    // Extended instruction decoding
    if ((instruction & 0x1FE00000) == 0x0B000000) {
        instr->mnemonic = "add";
    } else if ((instruction & 0x1FE00000) == 0x4B000000) {
        instr->mnemonic = "sub";
    } else if ((instruction & 0x1FE00000) == 0x6B000000) {
        instr->mnemonic = "subs";
    } else if ((instruction & 0x1FE00000) == 0x0A000000) {
        instr->mnemonic = "and";
    } else if ((instruction & 0x1FE00000) == 0x2A000000) {
        instr->mnemonic = "orr";
    } else if ((instruction & 0x1FE00000) == 0x4A000000) {
        instr->mnemonic = "eor";
    } else if ((instruction & 0x1FE00000) == 0x6A000000) {
        instr->mnemonic = "ands";
    } else if ((instruction & 0x1FE00000) == 0x1A000000) {
        instr->mnemonic = "adc";
    } else if ((instruction & 0x1FE00000) == 0x5A000000) {
        instr->mnemonic = "sbc";
    } else if ((instruction & 0x1FE00000) == 0x9A000000) {
        instr->mnemonic = "sbc";
    } else if ((instruction & 0x1FE00000) == 0x1B000000) {
        instr->mnemonic = "madd";
    } else if ((instruction & 0x1FE00000) == 0x9B000000) {
        instr->mnemonic = "msub";
    } else {
        instr->mnemonic = "unknown";
    }
    
    instr->operand_count = 3;
    
    // Destination register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rd;
    instr->operands[0].size = sf ? 8 : 4;
    
    // First source register
    instr->operands[1].type = OP_REG;
    instr->operands[1].value = rn;
    instr->operands[1].size = sf ? 8 : 4;
    
    // Second source register (with optional shift)
    instr->operands[2].type = OP_REG;
    instr->operands[2].value = rm;
    instr->operands[2].size = sf ? 8 : 4;
    
    return 4;
}

int arm64_decode_branch_register(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t opc = (instruction >> 21) & 0xF;
    uint32_t rn = (instruction >> 5) & 0x1F;
    
    // Determine instruction type
    if (opc == 0) {
        instr->mnemonic = "br";            // Branch to register
    } else if (opc == 1) {
        instr->mnemonic = "blr";           // Branch with link to register
    } else if (opc == 2) {
        instr->mnemonic = "ret";           // Return to register
    } else {
        instr->mnemonic = "br_unknown";
    }
    
    instr->operand_count = 1;
    
    // Target register (or default to X30 for RET)
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = (opc == 2 && rn == 30) ? 30 : rn;
    instr->operands[0].size = 8;
    
    return 4;
}

int arm64_decode_load_store_pair(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t opc = (instruction >> 30) & 0x3;
    uint32_t v = (instruction >> 26) & 0x1;
    uint32_t addressing = (instruction >> 23) & 0x3;
    uint32_t load = (instruction >> 22) & 0x1;
    uint32_t imm7 = (instruction >> 15) & 0x7F;
    uint32_t rt2 = (instruction >> 10) & 0x1F;
    uint32_t rn = (instruction >> 5) & 0x1F;
    uint32_t rt = instruction & 0x1F;
    
    // Sign extend immediate
    if (imm7 & 0x40) imm7 |= 0xFFFFFF80;
    
    // Determine instruction mnemonic
    if (load) {
        instr->mnemonic = "ldp";           // Load pair
    } else {
        instr->mnemonic = "stp";           // Store pair
    }
    
    instr->operand_count = 3;
    
    // First register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rt;
    instr->operands[0].size = (opc == 2) ? 8 : 4;
    
    // Second register
    instr->operands[1].type = OP_REG;
    instr->operands[1].value = rt2;
    instr->operands[1].size = (opc == 2) ? 8 : 4;
    
    // Memory operand
    instr->operands[2].type = OP_MEM;
    instr->operands[2].value = rn;
    instr->operands[2].size = 8;
    
    return 4;
}

int arm64_decode_compare_branch(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t sf = (instruction >> 31) & 0x1;
    uint32_t op = (instruction >> 24) & 0x1;
    uint32_t imm19 = (instruction >> 5) & 0x7FFFF;
    uint32_t rt = instruction & 0x1F;
    
    // Sign extend 19-bit immediate
    if (imm19 & 0x40000) imm19 |= 0xFFF80000;
    imm19 <<= 2; // Word-aligned
    
    if (op) {
        instr->mnemonic = "cbnz";          // Compare and branch if not zero
    } else {
        instr->mnemonic = "cbz";           // Compare and branch if zero
    }
    
    instr->operand_count = 2;
    
    // Source register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rt;
    instr->operands[0].size = sf ? 8 : 4;
    
    // Branch target
    instr->operands[1].type = OP_REL;
    instr->operands[1].value = imm19;
    instr->operands[1].size = 8;
    
    return 4;
}

int arm64_decode_test_branch(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t b5 = (instruction >> 31) & 0x1;
    uint32_t op = (instruction >> 24) & 0x1;
    uint32_t b40 = (instruction >> 19) & 0x1F;
    uint32_t imm14 = (instruction >> 5) & 0x3FFF;
    uint32_t rt = instruction & 0x1F;
    
    // Combine bit position
    uint32_t bit_pos = (b5 << 5) | b40;
    
    // Sign extend 14-bit immediate
    if (imm14 & 0x2000) imm14 |= 0xFFFFC000;
    imm14 <<= 2; // Word-aligned
    
    if (op) {
        instr->mnemonic = "tbnz";          // Test bit and branch if not zero
    } else {
        instr->mnemonic = "tbz";           // Test bit and branch if zero
    }
    
    instr->operand_count = 3;
    
    // Source register
    instr->operands[0].type = OP_REG;
    instr->operands[0].value = rt;
    instr->operands[0].size = b5 ? 8 : 4;
    
    // Bit position
    instr->operands[1].type = OP_IMM;
    instr->operands[1].value = bit_pos;
    instr->operands[1].size = 1;
    
    // Branch target
    instr->operands[2].type = OP_REL;
    instr->operands[2].value = imm14;
    instr->operands[2].size = 8;
    
    return 4;
}

int arm64_decode_system_register(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t l = (instruction >> 21) & 0x1;
    uint32_t op0 = (instruction >> 19) & 0x3;
    uint32_t op1 = (instruction >> 16) & 0x7;
    uint32_t crn = (instruction >> 12) & 0xF;
    uint32_t crm = (instruction >> 8) & 0xF;
    uint32_t op2 = (instruction >> 5) & 0x7;
    uint32_t rt = instruction & 0x1F;
    
    if (l) {
        instr->mnemonic = "mrs";           // Move from system register
    } else {
        instr->mnemonic = "msr";           // Move to system register
    }
    
    instr->operand_count = 2;
    
    if (l) {
        // MRS: destination is general register
        instr->operands[0].type = OP_REG;
        instr->operands[0].value = rt;
        instr->operands[0].size = 8;
        
        // Source is system register (encoded)
        instr->operands[1].type = OP_IMM;
        instr->operands[1].value = (op0 << 14) | (op1 << 11) | (crn << 7) | (crm << 3) | op2;
        instr->operands[1].size = 4;
    } else {
        // MSR: destination is system register
        instr->operands[0].type = OP_IMM;
        instr->operands[0].value = (op0 << 14) | (op1 << 11) | (crn << 7) | (crm << 3) | op2;
        instr->operands[0].size = 4;
        
        // Source is general register
        instr->operands[1].type = OP_REG;
        instr->operands[1].value = rt;
        instr->operands[1].size = 8;
    }
    
    return 4;
}

int arm64_decode_exception_generation(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t opc = (instruction >> 21) & 0x7;
    uint32_t imm16 = (instruction >> 5) & 0xFFFF;
    
    // Determine instruction type
    if (opc == 1) {
        instr->mnemonic = "svc";           // Supervisor call
    } else if (opc == 2) {
        instr->mnemonic = "hvc";           // Hypervisor call
    } else if (opc == 3) {
        instr->mnemonic = "smc";           // Secure monitor call
    } else if (opc == 0) {
        instr->mnemonic = "brk";           // Breakpoint
    } else {
        instr->mnemonic = "exc_unknown";
    }
    
    instr->operand_count = 1;
    
    // Immediate value
    instr->operands[0].type = OP_IMM;
    instr->operands[0].value = imm16;
    instr->operands[0].size = 2;
    
    return 4;
}

int arm64_decode_atomic_memory(uint32_t instruction, decoded_instruction_t *instr) {
    uint32_t size = (instruction >> 30) & 0x3;
    uint32_t v = (instruction >> 26) & 0x1;
    uint32_t a = (instruction >> 23) & 0x1;
    uint32_t r = (instruction >> 22) & 0x1;
    uint32_t o0 = (instruction >> 21) & 0x1;
    uint32_t rs = (instruction >> 16) & 0x1F;
    uint32_t o3 = (instruction >> 15) & 0x1;
    uint32_t rn = (instruction >> 5) & 0x1F;
    uint32_t rt = instruction & 0x1F;
    
    // Determine instruction type
    if (o0 == 0) {
        if (a && r) {
            instr->mnemonic = "ldaxr";     // Load acquire exclusive register
        } else if (a) {
            instr->mnemonic = "ldar";      // Load acquire register
        } else if (r) {
            instr->mnemonic = "ldxr";      // Load exclusive register
        } else {
            instr->mnemonic = "ld_unknown";
        }
    } else {
        if (a && r) {
            instr->mnemonic = "stlxr";     // Store release exclusive register
        } else if (a) {
            instr->mnemonic = "stlr";      // Store release register
        } else if (r) {
            instr->mnemonic = "stxr";      // Store exclusive register
        } else {
            instr->mnemonic = "st_unknown";
        }
    }
    
    instr->operand_count = (o0 == 0) ? 2 : 3;
    
    if (o0 == 0) {
        // Load operations
        instr->operands[0].type = OP_REG;
        instr->operands[0].value = rt;
        instr->operands[0].size = (size == 3) ? 8 : 4;
        
        instr->operands[1].type = OP_MEM;
        instr->operands[1].value = rn;
        instr->operands[1].size = 8;
    } else {
        // Store operations
        instr->operands[0].type = OP_REG;
        instr->operands[0].value = rs;
        instr->operands[0].size = 4;
        
        instr->operands[1].type = OP_REG;
        instr->operands[1].value = rt;
        instr->operands[1].size = (size == 3) ? 8 : 4;
        
        instr->operands[2].type = OP_MEM;
        instr->operands[2].value = rn;
        instr->operands[2].size = 8;
    }
    
    return 4;
}

int arm64_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr) {
    if (max_bytes < 4) return 0;
    
    // ARM64 instructions are little-endian 32-bit words
    uint32_t instruction = bytes[0] | (bytes[1] << 8) | (bytes[2] << 16) | (bytes[3] << 24);
    
    instr->address = address;
    instr->length = 4;
    instr->operand_count = 0;
    
    // Determine instruction class and decode
    arm64_instruction_class_t class = arm64_get_instruction_class(instruction);
    
    switch (class) {
        case ARM64_DATA_PROC_IMM:
            arm64_decode_data_proc_imm(instruction, instr);
            break;
        case ARM64_BRANCH_EXCEPTION:
            arm64_decode_branch(instruction, address, instr);
            break;
        case ARM64_LOAD_STORE:
            arm64_decode_load_store(instruction, instr);
            break;
        case ARM64_DATA_PROC_REG:
            arm64_decode_data_proc_reg(instruction, instr);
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

void arm64_print_instruction(const decoded_instruction_t *instr) {
    printf("%s", instr->mnemonic);
    
    for (int i = 0; i < instr->operand_count; i++) {
        if (i == 0) printf(" ");
        else printf(", ");
        
        switch (instr->operands[i].type) {
            case OP_REG:
                printf("%s", arm64_get_register_name(instr->operands[i].value & 31));
                break;
            case OP_IMM:
                printf("#0x%lX", (unsigned long)instr->operands[i].value);
                break;
            case OP_REL:
                printf("0x%016lX", (unsigned long)instr->operands[i].value);
                break;
            case OP_MEM:
                printf("[%s]", arm64_get_register_name(instr->operands[i].value & 31));
                break;
            default:
                printf("?");
                break;
        }
    }
}

int arm64_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output) {
    // Simplified assembler for ARM64
    if (!instruction || !output || max_output < 4) return -1;
    
    // Handle simple cases
    if (strcmp(instruction, "nop") == 0) {
        // NOP instruction in ARM64
        uint32_t nop_instr = 0xD503201F;
        output[0] = nop_instr & 0xFF;
        output[1] = (nop_instr >> 8) & 0xFF;
        output[2] = (nop_instr >> 16) & 0xFF;
        output[3] = (nop_instr >> 24) & 0xFF;
        return 4;
    }
    
    return -1; // Not implemented
}

// Architecture interface
const arch_interface_t arm64_interface = {
    .disassemble = arm64_disassemble,
    .assemble = arm64_assemble,
    .print_instruction = arm64_print_instruction,
    .get_register_name = arm64_get_register_name
};
