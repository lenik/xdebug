#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../../../../include/arch/arm64_instructions.h"

// Test ARM64 arithmetic instruction assembly
int test_arm64_arithmetic() {
    printf("Testing ARM64 arithmetic instructions...\n");
    
    decoded_instruction_t instr;
    uint8_t output[16];
    int result;
    
    // Test ADD instructions (64-bit)
    result = arm64_assemble("add x0, x1, x2", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ADD X0, X1, X2: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test SUB instructions (32-bit)
    result = arm64_assemble("sub w3, w4, #42", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("SUB W3, W4, #42: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test CMP instructions
    result = arm64_assemble("cmp x5, x6", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("CMP X5, X6: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test AND instructions
    result = arm64_assemble("and x7, x8, #0xFF", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("AND X7, X8, #0xFF: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test OR instructions
    result = arm64_assemble("orr x9, x10, x11", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ORR X9, X10, X11: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test XOR instructions
    result = arm64_assemble("eor x12, x13, x14", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("EOR X12, X13, X14: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test MOV instructions (64-bit immediate)
    result = arm64_assemble("mov x0, #0x1234567890ABCDEF", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOV X0, #0x1234567890ABCDEF: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test LSL (logical shift left)
    result = arm64_assemble("lsl x1, x2, #8", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("LSL X1, X2, #8: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    printf("ARM64 arithmetic tests completed successfully!\n");
    return 0;
}

int main() {
    return test_arm64_arithmetic();
}
