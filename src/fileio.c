#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include "../include/xdebug.h"

int write_memory_to_file(debugger_state_t *state, const char *filename, 
                        uint64_t start_addr, size_t length) {
    if (!state || !filename || !state->memory) {
        return -1;
    }
    
    if (start_addr >= MAX_MEMORY_SIZE) {
        fprintf(stderr, "Start address out of range\n");
        return -1;
    }
    
    if (start_addr + length > MAX_MEMORY_SIZE) {
        length = MAX_MEMORY_SIZE - start_addr;
    }
    
    FILE *file = fopen(filename, "wb");
    if (!file) {
        fprintf(stderr, "Error: Cannot create file '%s': %s\n", filename, strerror(errno));
        return -1;
    }
    
    size_t bytes_written = fwrite(&state->memory[start_addr], 1, length, file);
    fclose(file);
    
    if (bytes_written != length) {
        fprintf(stderr, "Error: Failed to write complete data\n");
        return -1;
    }
    
    printf("Wrote %zu bytes to '%s'\n", bytes_written, filename);
    return 0;
}

int load_file_to_memory(debugger_state_t *state, const char *filename, uint64_t addr) {
    if (!state || !filename || !state->memory) {
        return -1;
    }
    
    if (addr >= MAX_MEMORY_SIZE) {
        fprintf(stderr, "Load address out of range\n");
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
    
    if (addr + file_size > MAX_MEMORY_SIZE) {
        file_size = MAX_MEMORY_SIZE - addr;
        printf("Warning: File truncated to fit in memory\n");
    }
    
    size_t bytes_read = fread(&state->memory[addr], 1, file_size, file);
    fclose(file);
    
    if (bytes_read != (size_t)file_size) {
        fprintf(stderr, "Error: Failed to read complete file\n");
        return -1;
    }
    
    printf("Loaded %zu bytes from '%s' at address %04lX\n", bytes_read, filename, addr);
    return 0;
}

int enter_data_interactive(debugger_state_t *state, uint64_t addr) {
    if (!state || !state->memory) {
        return -1;
    }
    
    if (addr >= MAX_MEMORY_SIZE) {
        printf("Address out of range\n");
        return -1;
    }
    
    printf("Enter data at %04lX (hex bytes, space separated, Enter to finish):\n", addr);
    printf("%04lX  %02X.", addr, state->memory[addr]);
    
    char input[256];
    if (!fgets(input, sizeof(input), stdin)) {
        return -1;
    }
    
    // Parse hex bytes from input
    char *token = strtok(input, " \t\n");
    uint64_t current_addr = addr;
    
    while (token && current_addr < MAX_MEMORY_SIZE) {
        char *endptr;
        unsigned long value = strtoul(token, &endptr, 16);
        
        if (*endptr == '\0' && value <= 0xFF) {
            state->memory[current_addr] = (uint8_t)value;
            current_addr++;
        } else {
            printf("Invalid hex byte: %s\n", token);
        }
        
        token = strtok(NULL, " \t\n");
    }
    
    printf("Updated %lu bytes\n", current_addr - addr);
    return 0;
}
