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

int x86_prot_disassemble(uint8_t *bytes, size_t max_bytes, uint64_t address, decoded_instruction_t *instr);

// Test x86 protected mode arithmetic instruction disassembly
int test_x86_prot_disasm_arithmetic() {
    printf("Testing x86 protected mode arithmetic disassembly...\n");
    
    decoded_instruction_t instr;
    int result;
    
    // Test ADD EAX, EBX (01 D8)
    uint8_t add_eax_ebx[] = {0x01, 0xD8};
    result = x86_prot_disassemble(add_eax_ebx, sizeof(add_eax_ebx), 0x100, &instr);
    assert(result > 0);
    printf("01 D8 -> %s\n", instr.mnemonic);
    
    // Test ADD EAX, 0x12345678 (05 78 56 34 12)
    uint8_t add_eax_imm[] = {0x05, 0x78, 0x56, 0x34, 0x12};
    result = x86_prot_disassemble(add_eax_imm, sizeof(add_eax_imm), 0x100, &instr);
    assert(result > 0);
    printf("05 78 56 34 12 -> %s\n", instr.mnemonic);
    
    // Test SUB EAX, EBX (29 D8)
    uint8_t sub_eax_ebx[] = {0x29, 0xD8};
    result = x86_prot_disassemble(sub_eax_ebx, sizeof(sub_eax_ebx), 0x100, &instr);
    assert(result > 0);
    printf("29 D8 -> %s\n", instr.mnemonic);
    
    // Test CMP EDX, ECX (39 CA)
    uint8_t cmp_edx_ecx[] = {0x39, 0xCA};
    result = x86_prot_disassemble(cmp_edx_ecx, sizeof(cmp_edx_ecx), 0x100, &instr);
    assert(result > 0);
    printf("39 CA -> %s\n", instr.mnemonic);
    
    // Test AND EAX, 0xFF00FF00 (25 00 FF 00 FF)
    uint8_t and_eax_imm[] = {0x25, 0x00, 0xFF, 0x00, 0xFF};
    result = x86_prot_disassemble(and_eax_imm, sizeof(and_eax_imm), 0x100, &instr);
    assert(result > 0);
    printf("25 00 FF 00 FF -> %s\n", instr.mnemonic);
    
    // Test OR EDX, ESI (09 F2)
    uint8_t or_edx_esi[] = {0x09, 0xF2};
    result = x86_prot_disassemble(or_edx_esi, sizeof(or_edx_esi), 0x100, &instr);
    assert(result > 0);
    printf("09 F2 -> %s\n", instr.mnemonic);
    
    // Test XOR EAX, EAX (31 C0)
    uint8_t xor_eax_eax[] = {0x31, 0xC0};
    result = x86_prot_disassemble(xor_eax_eax, sizeof(xor_eax_eax), 0x100, &instr);
    assert(result > 0);
    printf("31 C0 -> %s\n", instr.mnemonic);
    
    // Test INC EAX (40)
    uint8_t inc_eax[] = {0x40};
    result = x86_prot_disassemble(inc_eax, sizeof(inc_eax), 0x100, &instr);
    assert(result > 0);
    printf("40 -> %s\n", instr.mnemonic);
    
    // Test DEC EBX (4B)
    uint8_t dec_ebx[] = {0x4B};
    result = x86_prot_disassemble(dec_ebx, sizeof(dec_ebx), 0x100, &instr);
    assert(result > 0);
    printf("4B -> %s\n", instr.mnemonic);
    
    printf("x86 protected mode arithmetic disassembly tests completed successfully!\n");
    return 0;
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;
    return test_x86_prot_disasm_arithmetic();
}
