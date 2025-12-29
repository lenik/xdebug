#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <stdint.h>

// Forward declarations
typedef struct {
    char mnemonic[32];
    char operands[64];
    uint64_t address;
    int length;
} decoded_instruction_t;

int x86_real_assemble(const char *instruction, uint64_t address, uint8_t *output, size_t max_output);

// Test x86 real mode memory instruction assembly
int test_x86_real_memory() {
    printf("Testing x86 real mode memory instructions...\n");
    
    uint8_t output[16];
    int result;
    
    // Test MOV instructions with immediate values
    result = x86_real_assemble("mov ax, 0x1234", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOV AX, 0x1234: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("mov al, 0x42", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOV AL, 0x42: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test MOV between registers
    result = x86_real_assemble("mov bx, ax", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOV BX, AX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("mov cl, dl", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOV CL, DL: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test stack operations
    result = x86_real_assemble("push ax", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("PUSH AX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("push bx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("PUSH BX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("pop cx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("POP CX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("pop dx", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("POP DX: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test string operations
    result = x86_real_assemble("movsb", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOVSB: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("movsw", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOVSW: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("stosb", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("STOSB: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("lodsw", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("LODSW: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    printf("x86 real mode memory tests completed successfully!\n");
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    return test_x86_real_memory();
}
