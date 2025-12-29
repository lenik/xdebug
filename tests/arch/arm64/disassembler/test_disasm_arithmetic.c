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

int arm64_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);

// Test ARM64 arithmetic instruction disassembly
int test_arm64_disasm_arithmetic() {
    printf("Testing ARM64 arithmetic disassembly...\n");
    
    decoded_instruction_t instr;
    int result;
    
    // Test ADD X0, X1, X2 (8B020020)
    uint8_t add_x0_x1_x2[] = {0x20, 0x00, 0x02, 0x8B};
    result = arm64_disassemble(add_x0_x1_x2, sizeof(add_x0_x1_x2), 0x100, &instr);
    assert(result > 0);
    printf("8B020020 -> %s\n", instr.mnemonic);
    
    // Test SUB W3, W4, #42 (5100A883)
    uint8_t sub_w3_w4_imm[] = {0x83, 0xA8, 0x00, 0x51};
    result = arm64_disassemble(sub_w3_w4_imm, sizeof(sub_w3_w4_imm), 0x100, &instr);
    assert(result > 0);
    printf("5100A883 -> %s\n", instr.mnemonic);
    
    // Test CMP X5, X6 (EB0600BF)
    uint8_t cmp_x5_x6[] = {0xBF, 0x00, 0x06, 0xEB};
    result = arm64_disassemble(cmp_x5_x6, sizeof(cmp_x5_x6), 0x100, &instr);
    assert(result > 0);
    printf("EB0600BF -> %s\n", instr.mnemonic);
    
    // Test AND X7, X8, #0xFF (92401D07)
    uint8_t and_x7_x8_imm[] = {0x07, 0x1D, 0x40, 0x92};
    result = arm64_disassemble(and_x7_x8_imm, sizeof(and_x7_x8_imm), 0x100, &instr);
    assert(result > 0);
    printf("92401D07 -> %s\n", instr.mnemonic);
    
    // Test ORR X9, X10, X11 (AA0B0149)
    uint8_t orr_x9_x10_x11[] = {0x49, 0x01, 0x0B, 0xAA};
    result = arm64_disassemble(orr_x9_x10_x11, sizeof(orr_x9_x10_x11), 0x100, &instr);
    assert(result > 0);
    printf("AA0B0149 -> %s\n", instr.mnemonic);
    
    // Test EOR X12, X13, X14 (CA0E01AC)
    uint8_t eor_x12_x13_x14[] = {0xAC, 0x01, 0x0E, 0xCA};
    result = arm64_disassemble(eor_x12_x13_x14, sizeof(eor_x12_x13_x14), 0x100, &instr);
    assert(result > 0);
    printf("CA0E01AC -> %s\n", instr.mnemonic);
    
    // Test MOV X0, #0x1234567890ABCDEF (D2BD9BDE F2A2468C F2C1A2F0 F2E02468)
    uint8_t mov_x0_imm[] = {0xDE, 0x9B, 0xBD, 0xD2};
    result = arm64_disassemble(mov_x0_imm, sizeof(mov_x0_imm), 0x100, &instr);
    assert(result > 0);
    printf("D2BD9BDE -> %s\n", instr.mnemonic);
    
    // Test LSL X1, X2, #8 (D3780441)
    uint8_t lsl_x1_x2_imm[] = {0x41, 0x04, 0x78, 0xD3};
    result = arm64_disassemble(lsl_x1_x2_imm, sizeof(lsl_x1_x2_imm), 0x100, &instr);
    assert(result > 0);
    printf("D3780441 -> %s\n", instr.mnemonic);
    
    // Test SIMD ADD V0.4S, V1.4S, V2.4S (4E228420)
    uint8_t simd_add[] = {0x20, 0x84, 0x22, 0x4E};
    result = arm64_disassemble(simd_add, sizeof(simd_add), 0x100, &instr);
    assert(result > 0);
    printf("4E228420 -> %s\n", instr.mnemonic);
    
    printf("ARM64 arithmetic disassembly tests completed successfully!\n");
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    return test_arm64_disasm_arithmetic();
}
