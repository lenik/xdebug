#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/xdebug.h"
#include "../include/arch/arch_common.h"

int disassemble_memory(debugger_state_t *state, uint64_t start_addr, size_t length) {
    if (!state || !state->memory) {
        return -1;
    }
    
    if (start_addr >= MAX_MEMORY_SIZE) {
        printf("Address out of range\n");
        return -1;
    }
    
    size_t end_addr = start_addr + length;
    if (end_addr > MAX_MEMORY_SIZE) {
        end_addr = MAX_MEMORY_SIZE;
    }
    
    printf("\nDisassembly from %04lX to %04lX (%s):\n", 
           start_addr, end_addr - 1, arch_to_string(state->arch));
    
    // Get the appropriate architecture interface
    const arch_interface_t *interface = get_arch_interface(state->arch);
    if (!interface) {
        printf("Unsupported architecture for disassembly\n");
        return -1;
    }
    
    uint64_t addr = start_addr;
    
    while (addr < end_addr) {
        size_t remaining = end_addr - addr;
        if (remaining == 0) break;
        
        decoded_instruction_t instr;
        int bytes_consumed = interface->disassemble(&state->memory[addr], remaining, addr, &instr);
        
        if (bytes_consumed <= 0) {
            // Unknown instruction or error, print as data byte
            printf("%04lX  %02X              db      %02X\n", 
                   addr, state->memory[addr], state->memory[addr]);
            addr++;
            continue;
        }
        
        // Print instruction bytes
        print_instruction_bytes(&state->memory[addr], bytes_consumed, addr);
        
        // Print disassembled instruction
        interface->print_instruction(&instr);
        printf("\n");
        
        addr += bytes_consumed;
    }
    
    return 0;
}
