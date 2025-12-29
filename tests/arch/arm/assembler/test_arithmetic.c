#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../../../../include/arch/arm_instructions.h"

// Test ARM arithmetic instruction assembly
int test_arm_arithmetic() {
    printf("Testing ARM arithmetic instructions...\n");
    
    decoded_instruction_t instr;
    uint8_t output[16];
    int result;
    
    // Test ADD instructions
    result = arm_assemble("add r0, r1, r2", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ADD R0, R1, R2: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test SUB instructions
    result = arm_assemble("sub r3, r4, #42", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("SUB R3, R4, #42: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test CMP instructions
    result = arm_assemble("cmp r5, r6", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("CMP R5, R6: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test AND instructions
    result = arm_assemble("and r7, r8, #0xFF", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("AND R7, R8, #0xFF: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test OR instructions
    result = arm_assemble("orr r9, r10, r11", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("ORR R9, R10, R11: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test XOR instructions
    result = arm_assemble("eor r12, r13, r14", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("EOR R12, R13, R14: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test MOV instructions
    result = arm_assemble("mov r0, #0x1234", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MOV R0, #0x1234: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    // Test MVN instructions (move not)
    result = arm_assemble("mvn r1, r2", 0x100, output, sizeof(output));
    assert(result > 0);
    printf("MVN R1, R2: ");
    for (int i = 0; i < result; i++) {
        printf("%02X ", output[i]);
    }
    printf("\n");
    
    printf("ARM arithmetic tests completed successfully!\n");
    return 0;
}

int main() {
    return test_arm_arithmetic();
}
