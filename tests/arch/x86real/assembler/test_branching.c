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

// Test x86 real mode branching instruction assembly
int test_x86_real_branching() {
    printf("Testing x86 real mode branching instructions...\n");
    
    uint8_t output[16];
    int result;
    
    // Test unconditional jumps
    result = x86_real_assemble("jmp 0x200", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("JMP 0x200: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test short jump
    result = x86_real_assemble("jmp short 0x110", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("JMP SHORT 0x110: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test conditional jumps
    result = x86_real_assemble("jz 0x120", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("JZ 0x120: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("jnz 0x130", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("JNZ 0x130: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("jc 0x140", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("JC 0x140: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("jnc 0x150", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("JNC 0x150: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test calls and returns
    result = x86_real_assemble("call 0x300", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("CALL 0x300: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("ret", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("RET: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    result = x86_real_assemble("ret 8", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("RET 8: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    printf("x86 real mode branching tests completed successfully!\n");
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    return test_x86_real_branching();
}
