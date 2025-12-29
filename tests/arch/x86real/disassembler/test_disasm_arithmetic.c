#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "../../../../include/arch/x86_real_instructions.h"

// Test x86 real mode arithmetic instruction disassembly
int test_x86_real_disasm_arithmetic() {
    printf("Testing x86 real mode arithmetic disassembly...\n");
    
    decoded_instruction_t instr;
    int result;
    
    // Test ADD AX, BX (01 D8)
    uint8_t add_ax_bx[] = {0x01, 0xD8};
    result = x86_real_disassemble(add_ax_bx, sizeof(add_ax_bx), 0x100, &instr);
    assert(result > 0);
    printf("01 D8 -> %s\n", instr.mnemonic);
    
    // Test ADD AL, 0x42 (04 42)
    uint8_t add_al_imm[] = {0x04, 0x42};
    result = x86_real_disassemble(add_al_imm, sizeof(add_al_imm), 0x100, &instr);
    assert(result > 0);
    printf("04 42 -> %s\n", instr.mnemonic);
    
    // Test SUB AX, BX (29 D8)
    uint8_t sub_ax_bx[] = {0x29, 0xD8};
    result = x86_real_disassemble(sub_ax_bx, sizeof(sub_ax_bx), 0x100, &instr);
    assert(result > 0);
    printf("29 D8 -> %s\n", instr.mnemonic);
    
    // Test CMP AL, BL (38 D8)
    uint8_t cmp_al_bl[] = {0x38, 0xD8};
    result = x86_real_disassemble(cmp_al_bl, sizeof(cmp_al_bl), 0x100, &instr);
    assert(result > 0);
    printf("38 D8 -> %s\n", instr.mnemonic);
    
    // Test AND AX, 0x00FF (25 FF 00)
    uint8_t and_ax_imm[] = {0x25, 0xFF, 0x00};
    result = x86_real_disassemble(and_ax_imm, sizeof(and_ax_imm), 0x100, &instr);
    assert(result > 0);
    printf("25 FF 00 -> %s\n", instr.mnemonic);
    
    // Test OR DX, CX (09 CA)
    uint8_t or_dx_cx[] = {0x09, 0xCA};
    result = x86_real_disassemble(or_dx_cx, sizeof(or_dx_cx), 0x100, &instr);
    assert(result > 0);
    printf("09 CA -> %s\n", instr.mnemonic);
    
    // Test XOR AX, AX (31 C0)
    uint8_t xor_ax_ax[] = {0x31, 0xC0};
    result = x86_real_disassemble(xor_ax_ax, sizeof(xor_ax_ax), 0x100, &instr);
    assert(result > 0);
    printf("31 C0 -> %s\n", instr.mnemonic);
    
    // Test INC AX (40)
    uint8_t inc_ax[] = {0x40};
    result = x86_real_disassemble(inc_ax, sizeof(inc_ax), 0x100, &instr);
    assert(result > 0);
    printf("40 -> %s\n", instr.mnemonic);
    
    // Test DEC BX (4B)
    uint8_t dec_bx[] = {0x4B};
    result = x86_real_disassemble(dec_bx, sizeof(dec_bx), 0x100, &instr);
    assert(result > 0);
    printf("4B -> %s\n", instr.mnemonic);
    
    printf("x86 real mode arithmetic disassembly tests completed successfully!\n");
    return 0;
}

int main() {
    return test_x86_real_disasm_arithmetic();
}
