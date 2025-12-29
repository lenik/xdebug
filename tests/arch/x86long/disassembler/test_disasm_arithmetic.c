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

int x86_long_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);

// Test x86 long mode arithmetic instruction disassembly
int test_x86_long_disasm_arithmetic() {
    printf("Testing x86 long mode arithmetic disassembly...\n");
    
    decoded_instruction_t instr;
    int result;
    
    // Test ADD RAX, RBX (REX.W + 01 D8)
    uint8_t add_rax_rbx[] = {0x48, 0x01, 0xD8};
    result = x86_long_disassemble(add_rax_rbx, sizeof(add_rax_rbx), 0x100, &instr);
    assert(result > 0);
    printf("48 01 D8 -> %s\n", instr.mnemonic);
    
    // Test SUB RAX, 0x12345678 (REX.W + 2D 78 56 34 12)
    uint8_t sub_rax_imm[] = {0x48, 0x2D, 0x78, 0x56, 0x34, 0x12};
    result = x86_long_disassemble(sub_rax_imm, sizeof(sub_rax_imm), 0x100, &instr);
    assert(result > 0);
    printf("48 2D 78 56 34 12 -> %s\n", instr.mnemonic);
    
    // Test CMP R8, R9 (REX.WRB + 39 C8)
    uint8_t cmp_r8_r9[] = {0x4D, 0x39, 0xC8};
    result = x86_long_disassemble(cmp_r8_r9, sizeof(cmp_r8_r9), 0x100, &instr);
    assert(result > 0);
    printf("4D 39 C8 -> %s\n", instr.mnemonic);
    
    // Test AND RAX, 0xFF00FF00FF00FF00 (REX.W + 25 00 FF 00 FF)
    uint8_t and_rax_imm[] = {0x48, 0x25, 0x00, 0xFF, 0x00, 0xFF};
    result = x86_long_disassemble(and_rax_imm, sizeof(and_rax_imm), 0x100, &instr);
    assert(result > 0);
    printf("48 25 00 FF 00 FF -> %s\n", instr.mnemonic);
    
    // Test OR R10, R11 (REX.WRB + 09 DA)
    uint8_t or_r10_r11[] = {0x4D, 0x09, 0xDA};
    result = x86_long_disassemble(or_r10_r11, sizeof(or_r10_r11), 0x100, &instr);
    assert(result > 0);
    printf("4D 09 DA -> %s\n", instr.mnemonic);
    
    // Test XOR RAX, RAX (REX.W + 31 C0)
    uint8_t xor_rax_rax[] = {0x48, 0x31, 0xC0};
    result = x86_long_disassemble(xor_rax_rax, sizeof(xor_rax_rax), 0x100, &instr);
    assert(result > 0);
    printf("48 31 C0 -> %s\n", instr.mnemonic);
    
    // Test PUSH R15 (REX.B + 57)
    uint8_t push_r15[] = {0x41, 0x57};
    result = x86_long_disassemble(push_r15, sizeof(push_r15), 0x100, &instr);
    assert(result > 0);
    printf("41 57 -> %s\n", instr.mnemonic);
    
    // Test POP R14 (REX.B + 5E)
    uint8_t pop_r14[] = {0x41, 0x5E};
    result = x86_long_disassemble(pop_r14, sizeof(pop_r14), 0x100, &instr);
    assert(result > 0);
    printf("41 5E -> %s\n", instr.mnemonic);
    
    printf("x86 long mode arithmetic disassembly tests completed successfully!\n");
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    return test_x86_long_disasm_arithmetic();
}
