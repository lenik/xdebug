#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../../../../include/arch/x86_long_instructions.h"

// Test x86 long mode arithmetic instruction assembly
int test_x86_long_arithmetic() {
    printf("Testing x86 long mode arithmetic instructions...\n");
    
    decoded_instruction_t instr;
    uint8_t output[16];
    int result;
    
    // Test ADD instructions with 64-bit operands
    result = x86_long_assemble("add rax, rbx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ADD RAX, RBX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test SUB instructions with 64-bit immediate
    result = x86_long_assemble("sub rax, 0x123456789ABCDEF0", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("SUB RAX, 0x123456789ABCDEF0: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test CMP instructions with extended registers
    result = x86_long_assemble("cmp r8, r9", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("CMP R8, R9: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test AND instructions with 64-bit mask
    result = x86_long_assemble("and rax, 0xFF00FF00FF00FF00", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("AND RAX, 0xFF00FF00FF00FF00: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test OR instructions with extended registers
    result = x86_long_assemble("or r10, r11", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("OR R10, R11: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test XOR instructions (64-bit zeroing)
    result = x86_long_assemble("xor rax, rax", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("XOR RAX, RAX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test operations on 32-bit parts of 64-bit registers
    result = x86_long_assemble("add eax, ebx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ADD EAX, EBX (32-bit in 64-bit mode): ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test REX prefix with extended registers
    result = x86_long_assemble("mov r15, 0x1234567890ABCDEF", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOV R15, 0x1234567890ABCDEF: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    printf("x86 long mode arithmetic tests completed successfully!\n");
    return 0;
}

int main() {
    return test_x86_long_arithmetic();
}
