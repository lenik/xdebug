#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/xdebug.h"
#include "../include/arch/arch_common.h"

// Simple x86 assembler - maps mnemonics to opcodes
typedef struct {
    const char *mnemonic;
    uint8_t opcode;
    int operand_type; // 0=none, 1=byte, 2=word, 3=register
} asm_instruction_t;

static asm_instruction_t x86_asm_table[] = {
    {"nop", 0x90, 0},
    {"ret", 0xC3, 0},
    {"int", 0xCD, 1},
    {"mov al,", 0xB0, 1},
    {"mov cl,", 0xB1, 1},
    {"mov dl,", 0xB2, 1},
    {"mov bl,", 0xB3, 1},
    {"mov ah,", 0xB4, 1},
    {"mov ch,", 0xB5, 1},
    {"mov dh,", 0xB6, 1},
    {"mov bh,", 0xB7, 1},
    {"mov ax,", 0xB8, 2},
    {"mov cx,", 0xB9, 2},
    {"mov dx,", 0xBA, 2},
    {"mov bx,", 0xBB, 2},
    {"mov sp,", 0xBC, 2},
    {"mov bp,", 0xBD, 2},
    {"mov si,", 0xBE, 2},
    {"mov di,", 0xBF, 2},
    {"jmp", 0xEB, 1},
    {"call", 0xE8, 2},
    {"jz", 0x74, 1},
    {"jnz", 0x75, 1},
    {NULL, 0, 0}
};

static void trim_whitespace(char *str) {
    char *end;
    
    // Trim leading space
    while (isspace((unsigned char)*str)) str++;
    
    // All spaces?
    if (*str == 0) return;
    
    // Trim trailing space
    end = str + strlen(str) - 1;
    while (end > str && isspace((unsigned char)*end)) end--;
    
    // Write new null terminator
    end[1] = '\0';
}

static int parse_operand(const char *operand_str, uint32_t *value) {
    if (!operand_str || !value) return -1;
    
    char *endptr;
    
    // Try to parse as hex (with or without 0x prefix)
    if (strncmp(operand_str, "0x", 2) == 0) {
        *value = strtoul(operand_str + 2, &endptr, 16);
    } else {
        *value = strtoul(operand_str, &endptr, 16);
        if (*endptr != '\0') {
            // Try decimal
            *value = strtoul(operand_str, &endptr, 10);
        }
    }
    
    return (*endptr == '\0') ? 0 : -1;
}

int assemble_instruction(debugger_state_t *state, uint64_t addr, const char *instruction) {
    if (!state || !instruction || addr >= MAX_MEMORY_SIZE) {
        return -1;
    }
    
    // Get the appropriate architecture interface
    const arch_interface_t *interface = get_arch_interface(state->arch);
    if (!interface || !interface->assemble) {
        // Fall back to old assembler for backward compatibility
        return assemble_instruction_legacy(state, addr, instruction);
    }
    
    uint8_t output[16]; // Maximum instruction size
    int bytes_written = interface->assemble(instruction, addr, output, sizeof(output));
    
    if (bytes_written > 0) {
        // Copy assembled bytes to memory
        for (int i = 0; i < bytes_written && (addr + i) < MAX_MEMORY_SIZE; i++) {
            state->memory[addr + i] = output[i];
        }
        
        // Print assembled instruction
        printf("%04lX  ", addr);
        for (int i = 0; i < bytes_written; i++) {
            printf("%02X", output[i]);
        }
        printf("  %s\n", instruction);
        
        return bytes_written;
    }
    
    // Fall back to legacy assembler if architecture-specific assembler fails
    return assemble_instruction_legacy(state, addr, instruction);
}

// Legacy assembler function (renamed from original)
int assemble_instruction_legacy(debugger_state_t *state, uint64_t addr, const char *instruction) {
    if (!state || !instruction || addr >= MAX_MEMORY_SIZE) {
        return -1;
    }
    
    char inst_copy[256];
    strncpy(inst_copy, instruction, sizeof(inst_copy) - 1);
    inst_copy[sizeof(inst_copy) - 1] = '\0';
    
    // Convert to lowercase for matching
    for (char *p = inst_copy; *p; p++) {
        *p = tolower(*p);
    }
    
    trim_whitespace(inst_copy);
    
    // Find matching instruction
    for (int i = 0; x86_asm_table[i].mnemonic != NULL; i++) {
        const char *mnemonic = x86_asm_table[i].mnemonic;
        size_t mnemonic_len = strlen(mnemonic);
        
        if (strncmp(inst_copy, mnemonic, mnemonic_len) == 0) {
            // Found matching instruction
            state->memory[addr] = x86_asm_table[i].opcode;
            
            int bytes_written = 1;
            
            if (x86_asm_table[i].operand_type > 0) {
                // Parse operand
                const char *operand_start = inst_copy + mnemonic_len;
                while (isspace(*operand_start)) operand_start++;
                
                uint32_t operand_value;
                if (parse_operand(operand_start, &operand_value) == 0) {
                    if (x86_asm_table[i].operand_type == 1) {
                        // Byte operand
                        if (addr + 1 < MAX_MEMORY_SIZE) {
                            state->memory[addr + 1] = (uint8_t)operand_value;
                            bytes_written = 2;
                        }
                    } else if (x86_asm_table[i].operand_type == 2) {
                        // Word operand (little endian)
                        if (addr + 2 < MAX_MEMORY_SIZE) {
                            state->memory[addr + 1] = (uint8_t)(operand_value & 0xFF);
                            state->memory[addr + 2] = (uint8_t)((operand_value >> 8) & 0xFF);
                            bytes_written = 3;
                        }
                    }
                } else {
                    printf("Invalid operand: %s\n", operand_start);
                    return -1;
                }
            }
            
            printf("%04lX  ", addr);
            for (int j = 0; j < bytes_written; j++) {
                printf("%02X", state->memory[addr + j]);
            }
            printf("  %s\n", instruction);
            
            return bytes_written;
        }
    }
    
    printf("Unknown instruction: %s\n", instruction);
    return -1;
}

int interactive_assembler(debugger_state_t *state, uint64_t start_addr) {
    if (!state) return -1;
    
    printf("Assembly mode at %04lX. Enter instructions, empty line to exit:\n", start_addr);
    
    uint64_t current_addr = start_addr;
    char input[256];
    
    while (current_addr < MAX_MEMORY_SIZE) {
        printf("%04lX  ", current_addr);
        fflush(stdout);
        
        if (!fgets(input, sizeof(input), stdin)) {
            break;
        }
        
        // Remove trailing newline
        size_t len = strlen(input);
        if (len > 0 && input[len - 1] == '\n') {
            input[len - 1] = '\0';
        }
        
        // Empty line exits
        if (strlen(input) == 0) {
            break;
        }
        
        int bytes_written = assemble_instruction(state, current_addr, input);
        if (bytes_written > 0) {
            current_addr += bytes_written;
        }
    }
    
    printf("Assembly complete. %lu bytes assembled.\n", current_addr - start_addr);
    return 0;
}
