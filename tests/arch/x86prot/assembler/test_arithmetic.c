#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../../../../include/arch/x86_prot_instructions.h"

// Test x86 protected mode arithmetic instruction assembly
int test_x86_prot_arithmetic() {
    printf("Testing x86 protected mode arithmetic instructions...\n");
    
    decoded_instruction_t instr;
    uint8_t output[16];
    int result;
    
    // Test ADD instructions with 32-bit operands
    result = x86_prot_assemble("add eax, ebx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ADD EAX, EBX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test SUB instructions with 32-bit immediate
    result = x86_prot_assemble("sub eax, 0x12345678", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("SUB EAX, 0x12345678: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test CMP instructions
    result = x86_prot_assemble("cmp edx, ecx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("CMP EDX, ECX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test AND instructions with 32-bit mask
    result = x86_prot_assemble("and eax, 0xFF00FF00", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("AND EAX, 0xFF00FF00: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test OR instructions
    result = x86_prot_assemble("or edx, esi", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("OR EDX, ESI: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test XOR instructions (common zeroing pattern)
    result = x86_prot_assemble("xor eax, eax", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("XOR EAX, EAX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test INC/DEC instructions on 32-bit registers
    result = x86_prot_assemble("inc eax", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("INC EAX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_prot_assemble("dec ebx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("DEC EBX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    printf("x86 protected mode arithmetic tests completed successfully!\n");
    return 0;
}

int main() {
    return test_x86_prot_arithmetic();
}
