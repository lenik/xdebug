#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>

// Forward declarations to avoid including full xdebug.h
typedef struct {
    char mnemonic[32];
    char operands[64];
    uint64_t address;
    int length;
} decoded_instruction_t;

int x86_real_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);

// Test x86 real mode arithmetic instruction assembly
int test_x86_real_arithmetic() {
    printf("Testing x86 real mode arithmetic instructions...\n");
    
    uint8_t output[16];
    int result;
    
    // Test ADD instructions
    result = x86_real_assemble("add ax, bx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ADD AX, BX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test SUB instructions
    result = x86_real_assemble("sub ax, 42", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("SUB AX, 42: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test CMP instructions
    result = x86_real_assemble("cmp al, bl", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("CMP AL, BL: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test AND instructions
    result = x86_real_assemble("and ax, 0xFF00", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("AND AX, 0xFF00: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test OR instructions
    result = x86_real_assemble("or dx, cx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("OR DX, CX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test XOR instructions
    result = x86_real_assemble("xor ax, ax", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("XOR AX, AX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test INC/DEC instructions
    result = x86_real_assemble("inc ax", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("INC AX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("dec bx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("DEC BX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    printf("x86 real mode arithmetic tests completed successfully!\n");
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc; // Suppress unused parameter warning
    (void)argv; // Suppress unused parameter warning
    return test_x86_real_arithmetic();
}
