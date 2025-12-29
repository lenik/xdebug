#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../include/xdebug.h"

int init_debugger(debugger_state_t *state, arch_type_t arch) {
    if (!state) {
        return -1;
    }
    
    memset(state, 0, sizeof(debugger_state_t));
    
    state->arch = arch;
    state->memory = malloc(MAX_MEMORY_SIZE);
    if (!state->memory) {
        fprintf(stderr, "Error: Failed to allocate memory\n");
        return -1;
    }
    
    state->memory_size = MAX_MEMORY_SIZE;
    state->current_address = 0x0100; // Default DOS-style start address
    state->entry_point = 0x0100;
    state->num_breakpoints = 0;
    state->running = false;
    state->trace_mode = false;
    
    // Initialize memory to zero
    memset(state->memory, 0, MAX_MEMORY_SIZE);
    
    return 0;
}

void cleanup_debugger(debugger_state_t *state) {
    if (state && state->memory) {
        free(state->memory);
        state->memory = NULL;
    }
}

int load_binary(debugger_state_t *state, const char *filename) {
    if (!state || !filename) {
        return -1;
    }
    
    FILE *file = fopen(filename, "rb");
    if (!file) {
        fprintf(stderr, "Error: Cannot open file '%s': %s\n", filename, strerror(errno));
        return -1;
    }
    
    // Get file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);
    
    if (file_size <= 0) {
        fprintf(stderr, "Error: Invalid file size\n");
        fclose(file);
        return -1;
    }
    
    if (file_size > MAX_MEMORY_SIZE) {
        fprintf(stderr, "Error: File too large (%ld bytes, max %d bytes)\n", 
                file_size, MAX_MEMORY_SIZE);
        fclose(file);
        return -1;
    }
    
    // Load file into memory
    size_t bytes_read = fread(state->memory, 1, file_size, file);
    if (bytes_read != (size_t)file_size) {
        fprintf(stderr, "Error: Failed to read complete file\n");
        fclose(file);
        return -1;
    }
    
    fclose(file);
    
    // Store filename and update state
    strncpy(state->filename, filename, MAX_FILENAME_LEN - 1);
    state->filename[MAX_FILENAME_LEN - 1] = '\0';
    state->memory_size = bytes_read;
    
    printf("Loaded %zu bytes from '%s'\n", bytes_read, filename);
    return 0;
}

void dump_memory(debugger_state_t *state, uint64_t start_addr, size_t length) {
    if (!state || !state->memory) {
        return;
    }
    
    if (start_addr >= MAX_MEMORY_SIZE) {
        printf("Address out of range\n");
        return;
    }
    
    size_t end_addr = start_addr + length;
    if (end_addr > MAX_MEMORY_SIZE) {
        end_addr = MAX_MEMORY_SIZE;
    }
    
    printf("\nMemory dump from %04lX to %04lX:\n", start_addr, end_addr - 1);
    
    for (uint64_t addr = start_addr; addr < end_addr; addr += 16) {
        printf("%04lX  ", addr);
        
        // Print hex bytes
        for (int i = 0; i < 16 && (addr + i) < end_addr; i++) {
            if (i == 8) printf(" ");
            printf("%02X ", state->memory[addr + i]);
        }
        
        // Pad if less than 16 bytes
        for (int i = (end_addr - addr); i < 16; i++) {
            if (i == 8) printf(" ");
            printf("   ");
        }
        
        printf(" ");
        
        // Print ASCII representation
        for (int i = 0; i < 16 && (addr + i) < end_addr; i++) {
            uint8_t byte = state->memory[addr + i];
            printf("%c", (byte >= 32 && byte <= 126) ? byte : '.');
        }
        
        printf("\n");
    }
}

int set_breakpoint(debugger_state_t *state, uint64_t address) {
    if (!state || state->num_breakpoints >= MAX_BREAKPOINTS) {
        return -1;
    }
    
    // Check if breakpoint already exists
    for (int i = 0; i < state->num_breakpoints; i++) {
        if (state->breakpoints[i].address == address) {
            state->breakpoints[i].enabled = true;
            printf("Breakpoint at %04lX re-enabled\n", address);
            return 0;
        }
    }
    
    // Add new breakpoint
    state->breakpoints[state->num_breakpoints].address = address;
    state->breakpoints[state->num_breakpoints].enabled = true;
    state->num_breakpoints++;
    
    printf("Breakpoint set at %04lX\n", address);
    return 0;
}

int remove_breakpoint(debugger_state_t *state, uint64_t address) {
    if (!state) {
        return -1;
    }
    
    for (int i = 0; i < state->num_breakpoints; i++) {
        if (state->breakpoints[i].address == address) {
            // Shift remaining breakpoints down
            for (int j = i; j < state->num_breakpoints - 1; j++) {
                state->breakpoints[j] = state->breakpoints[j + 1];
            }
            state->num_breakpoints--;
            printf("Breakpoint at %04lX removed\n", address);
            return 0;
        }
    }
    
    printf("No breakpoint found at %04lX\n", address);
    return -1;
}

void print_registers(debugger_state_t *state) {
    if (!state) {
        return;
    }
    
    printf("\nRegisters (simulated for %s):\n", arch_to_string(state->arch));
    
    switch (state->arch) {
        case ARCH_X86:
            printf("AX=0000  BX=0000  CX=0000  DX=0000  SP=FFFE  BP=0000  SI=0000  DI=0000\n");
            printf("DS=0000  ES=0000  SS=0000  CS=0000  IP=%04lX   NV UP EI PL NZ NA PO NC\n", 
                   state->current_address);
            break;
        case ARCH_X86_64:
            printf("RAX=0000000000000000  RBX=0000000000000000  RCX=0000000000000000\n");
            printf("RDX=0000000000000000  RSI=0000000000000000  RDI=0000000000000000\n");
            printf("RBP=0000000000000000  RSP=0000000000000000  RIP=%016lX\n", 
                   state->current_address);
            break;
        case ARCH_ARM:
            printf("R0=00000000  R1=00000000  R2=00000000  R3=00000000\n");
            printf("R4=00000000  R5=00000000  R6=00000000  R7=00000000\n");
            printf("R8=00000000  R9=00000000  R10=00000000 R11=00000000\n");
            printf("R12=00000000 SP=00000000  LR=00000000  PC=%08lX\n", 
                   state->current_address);
            break;
        case ARCH_ARM64:
            printf("X0=0000000000000000   X1=0000000000000000   X2=0000000000000000\n");
            printf("X3=0000000000000000   X4=0000000000000000   X5=0000000000000000\n");
            printf("SP=0000000000000000   PC=%016lX\n", state->current_address);
            break;
        default:
            printf("Register display not implemented for this architecture\n");
            break;
    }
}
