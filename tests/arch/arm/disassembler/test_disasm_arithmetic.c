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

int arm_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);

// Test ARM arithmetic instruction disassembly
int test_arm_disasm_arithmetic() {
    printf("Testing ARM arithmetic disassembly...\n");
    
    decoded_instruction_t instr;
    int result;
    
    // Test ADD R0, R1, R2 (E0810002)
    uint8_t add_r0_r1_r2[] = {0x02, 0x00, 0x81, 0xE0};
    result = arm_disassemble(add_r0_r1_r2, sizeof(add_r0_r1_r2), 0x100, &instr);
    assert(result > 0);
    printf("E0810002 -> %s\n", instr.mnemonic);
    
    // Test SUB R3, R4, #42 (E244302A)
    uint8_t sub_r3_r4_imm[] = {0x2A, 0x30, 0x44, 0xE2};
    result = arm_disassemble(sub_r3_r4_imm, sizeof(sub_r3_r4_imm), 0x100, &instr);
    assert(result > 0);
    printf("E244302A -> %s\n", instr.mnemonic);
    
    // Test CMP R5, R6 (E1550006)
    uint8_t cmp_r5_r6[] = {0x06, 0x00, 0x55, 0xE1};
    result = arm_disassemble(cmp_r5_r6, sizeof(cmp_r5_r6), 0x100, &instr);
    assert(result > 0);
    printf("E1550006 -> %s\n", instr.mnemonic);
    
    // Test AND R7, R8, #0xFF (E20870FF)
    uint8_t and_r7_r8_imm[] = {0xFF, 0x70, 0x08, 0xE2};
    result = arm_disassemble(and_r7_r8_imm, sizeof(and_r7_r8_imm), 0x100, &instr);
    assert(result > 0);
    printf("E20870FF -> %s\n", instr.mnemonic);
    
    // Test ORR R9, R10, R11 (E18A900B)
    uint8_t orr_r9_r10_r11[] = {0x0B, 0x90, 0x8A, 0xE1};
    result = arm_disassemble(orr_r9_r10_r11, sizeof(orr_r9_r10_r11), 0x100, &instr);
    assert(result > 0);
    printf("E18A900B -> %s\n", instr.mnemonic);
    
    // Test EOR R12, R13, R14 (E02DC00E)
    uint8_t eor_r12_r13_r14[] = {0x0E, 0xC0, 0x2D, 0xE0};
    result = arm_disassemble(eor_r12_r13_r14, sizeof(eor_r12_r13_r14), 0x100, &instr);
    assert(result > 0);
    printf("E02DC00E -> %s\n", instr.mnemonic);
    
    // Test MOV R0, #0x1234 (E3A00C4D)
    uint8_t mov_r0_imm[] = {0x4D, 0x0C, 0xA0, 0xE3};
    result = arm_disassemble(mov_r0_imm, sizeof(mov_r0_imm), 0x100, &instr);
    assert(result > 0);
    printf("E3A00C4D -> %s\n", instr.mnemonic);
    
    // Test MVN R1, R2 (E1E01002)
    uint8_t mvn_r1_r2[] = {0x02, 0x10, 0xE0, 0xE1};
    result = arm_disassemble(mvn_r1_r2, sizeof(mvn_r1_r2), 0x100, &instr);
    assert(result > 0);
    printf("E1E01002 -> %s\n", instr.mnemonic);
    
    printf("ARM arithmetic disassembly tests completed successfully!\n");
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    return test_arm_disasm_arithmetic();
}
