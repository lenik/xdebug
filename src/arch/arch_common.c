#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../../include/arch/arch_common.h"
#include "../../include/arch/x86_instructions.h"
#include "../../include/arch/x86_64_instructions.h"
#include "../../include/arch/arm_instructions.h"
#include "../../include/arch/arm64_instructions.h"
#include "../../include/arch/x86_real_instructions.h"
#include "../../include/arch/x86_prot_instructions.h"
#include "../../include/arch/x86_long_instructions.h"

const arch_interface_t* get_arch_interface(arch_type_t arch) {
    switch (arch) {
        case ARCH_X86:
            return &x86_interface;
        case ARCH_X86_64:
            return &x86_64_interface;
        case ARCH_ARM:
            return &arm_interface;
        case ARCH_ARM64:
            return &arm64_interface;
        case ARCH_X86_REAL:
            return &x86_real_interface;
        case ARCH_X86_PROT:
            return &x86_prot_interface;
        case ARCH_X86_LONG:
            return &x86_long_interface;
        default:
            return NULL;
    }
}

void print_instruction_bytes(uint8_t *bytes, int length, uint64_t address) {
    printf("%04lX  ", address);
    
    // Print hex bytes (up to 6 bytes for consistent formatting)
    for (int i = 0; i < length && i < 6; i++) {
        printf("%02X", bytes[i]);
    }
    
    // Pad to consistent width
    for (int i = length; i < 6; i++) {
        printf("  ");
    }
    
    printf("  ");
}

void print_decoded_instruction(const decoded_instruction_t *instr) {
    if (!instr) return;
    
    // Get the appropriate architecture interface
    const arch_interface_t *interface = NULL;
    
    // Determine architecture from instruction characteristics
    // This is a simplified approach - in practice, you'd track the current architecture
    if (instr->length == 4) {
        // Assume ARM/ARM64 for 4-byte instructions
        interface = &arm_interface; // Default to ARM for now
    } else {
        // Assume x86/x86_64 for variable-length instructions
        interface = &x86_interface; // Default to x86 for now
    }
    
    if (interface && interface->print_instruction) {
        interface->print_instruction(instr);
    } else {
        // Fallback generic printing
        printf("%s", instr->mnemonic);
        for (int i = 0; i < instr->operand_count; i++) {
            if (i == 0) printf(" ");
            else printf(", ");
            
            switch (instr->operands[i].type) {
                case OP_REG:
                    printf("r%d", instr->operands[i].value);
                    break;
                case OP_IMM:
                    printf("#0x%X", instr->operands[i].value);
                    break;
                case OP_REL:
                    printf("0x%lX", (unsigned long)instr->operands[i].value);
                    break;
                case OP_MEM:
                    printf("[0x%X]", instr->operands[i].value);
                    break;
                default:
                    printf("?");
                    break;
            }
        }
    }
    printf("\n");
}
