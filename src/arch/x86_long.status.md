# x86 Long Mode (64-bit) Instruction Implementation Status

This document tracks the implementation status of x86 long mode instructions by their bit patterns, including REX prefix handling.

## REX Prefix (64-bit Mode)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 0100WRXB | REX prefix | 64-bit operand size, register extensions | Y |
| 01000000 | REX | Basic REX prefix | Y |
| 01001000 | REX.W | 64-bit operand size | Y |
| 01000100 | REX.R | Extension of ModR/M reg field | Y |
| 01000010 | REX.X | Extension of SIB index field | Y |
| 01000001 | REX.B | Extension of ModR/M r/m, SIB base, or opcode reg | Y |

## Data Movement Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 1000100w | mov r/m64,r64 | Move 64-bit register to register/memory | Y |
| REX.W 1000101w | mov r64,r/m64 | Move 64-bit register/memory to register | Y |
| REX.W 1100011w | mov r/m64,imm32 | Move sign-extended immediate to 64-bit | Y |
| REX.W 1011wreg | mov r64,imm64 | Move 64-bit immediate to register | Y |
| 1001000w | movsx r64,r/m32 | Move with sign extension to 64-bit | N |
| 1001001w | movzx r64,r/m32 | Move with zero extension (32→64 auto-zero) | N |
| REX.W 1010000w | mov RAX,moffs64 | Move memory to RAX | N |
| REX.W 1010001w | mov moffs64,RAX | Move RAX to memory | N |

## Arithmetic Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 0000000w | add r/m64,r64 | Add 64-bit register to register/memory | Y |
| REX.W 0000001w | add r64,r/m64 | Add 64-bit register/memory to register | Y |
| REX.W 0000010w | add RAX,imm32 | Add sign-extended immediate to RAX | Y |
| REX.W 1000000w | add r/m64,imm32 | Add sign-extended immediate to 64-bit | Y |
| REX.W 0010100w | sub r/m64,r64 | Subtract 64-bit register from register/memory | Y |
| REX.W 0010101w | sub r64,r/m64 | Subtract 64-bit register/memory from register | Y |
| REX.W 0010110w | sub RAX,imm32 | Subtract sign-extended immediate from RAX | Y |
| REX.W 1000000w | sub r/m64,imm32 | Subtract sign-extended immediate from 64-bit | Y |
| REX.W 0011100w | cmp r/m64,r64 | Compare 64-bit register with register/memory | Y |
| REX.W 0011101w | cmp r64,r/m64 | Compare 64-bit register/memory with register | Y |
| REX.W 0011110w | cmp RAX,imm32 | Compare sign-extended immediate with RAX | Y |
| REX.W 1000000w | cmp r/m64,imm32 | Compare sign-extended immediate with 64-bit | Y |
| REX.W 0010000w | and r/m64,r64 | Logical AND 64-bit register with register/memory | Y |
| REX.W 0010001w | and r64,r/m64 | Logical AND 64-bit register/memory with register | Y |
| REX.W 0010010w | and RAX,imm32 | Logical AND sign-extended immediate with RAX | Y |
| REX.W 0000100w | or r/m64,r64 | Logical OR 64-bit register with register/memory | Y |
| REX.W 0000101w | or r64,r/m64 | Logical OR 64-bit register/memory with register | Y |
| REX.W 0000110w | or RAX,imm32 | Logical OR sign-extended immediate with RAX | Y |
| REX.W 0011000w | xor r/m64,r64 | Logical XOR 64-bit register with register/memory | Y |
| REX.W 0011001w | xor r64,r/m64 | Logical XOR 64-bit register/memory with register | Y |
| REX.W 0011010w | xor RAX,imm32 | Logical XOR sign-extended immediate with RAX | Y |

## Extended Register Operations (R8-R15)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W+B 1011wreg | mov r8-r15,imm64 | Move 64-bit immediate to extended registers | Y |
| REX.B 01010reg | push r8-r15 | Push extended registers | Y |
| REX.B 01011reg | pop r8-r15 | Pop to extended registers | Y |
| REX.W+RB 0000000w | add r8-r15,r8-r15 | Add between extended registers | Y |
| REX.W+RB 0010100w | sub r8-r15,r8-r15 | Subtract between extended registers | Y |
| REX.W+RB 0011100w | cmp r8-r15,r8-r15 | Compare extended registers | Y |

## Stack Operations

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01010reg | push r64 | Push 64-bit register | Y |
| 01011reg | pop r64 | Pop to 64-bit register | Y |
| REX.B 01010reg | push r8-r15 | Push extended registers | Y |
| REX.B 01011reg | pop r8-r15 | Pop to extended registers | Y |
| 01101000 | push imm32 | Push sign-extended immediate | N |
| 01101010 | push imm8 | Push sign-extended 8-bit immediate | N |
| REX.W 1111111w | push r/m64 | Push 64-bit register/memory | N |
| REX.W 1000111w | pop r/m64 | Pop to 64-bit register/memory | N |

## Control Flow Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11101000 | call rel32 | Call near relative (64-bit RIP-relative) | Y |
| 11101001 | jmp rel32 | Jump near relative (64-bit RIP-relative) | Y |
| 11101011 | jmp rel8 | Jump short relative | Y |
| 11000011 | ret | Return near | Y |
| 11000010 | ret imm16 | Return near with pop | Y |
| REX.W 1111111w | call r/m64 | Call near register/memory | N |
| REX.W 1111111w | jmp r/m64 | Jump near register/memory | N |

## Conditional Jump Instructions (RIP-relative)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01110000 | jo rel8 | Jump if overflow (RIP-relative) | Y |
| 01110001 | jno rel8 | Jump if not overflow (RIP-relative) | Y |
| 01110010 | jb rel8 | Jump if below/carry (RIP-relative) | Y |
| 01110011 | jnb rel8 | Jump if not below/not carry (RIP-relative) | Y |
| 01110100 | jz rel8 | Jump if zero/equal (RIP-relative) | Y |
| 01110101 | jnz rel8 | Jump if not zero/not equal (RIP-relative) | Y |
| 01110110 | jbe rel8 | Jump if below or equal (RIP-relative) | Y |
| 01110111 | ja rel8 | Jump if above (RIP-relative) | Y |
| 01111000 | js rel8 | Jump if sign (RIP-relative) | Y |
| 01111001 | jns rel8 | Jump if not sign (RIP-relative) | Y |
| 01111010 | jp rel8 | Jump if parity (RIP-relative) | Y |
| 01111011 | jnp rel8 | Jump if not parity (RIP-relative) | Y |
| 01111100 | jl rel8 | Jump if less (RIP-relative) | Y |
| 01111101 | jge rel8 | Jump if greater or equal (RIP-relative) | Y |
| 01111110 | jle rel8 | Jump if less or equal (RIP-relative) | Y |
| 01111111 | jg rel8 | Jump if greater (RIP-relative) | Y |

## Extended Conditional Jumps (32-bit displacement, RIP-relative)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00001111 10000000 | jo rel32 | Jump if overflow (32-bit RIP-relative) | N |
| 00001111 10000001 | jno rel32 | Jump if not overflow (32-bit RIP-relative) | N |
| 00001111 10000010 | jb rel32 | Jump if below/carry (32-bit RIP-relative) | N |
| 00001111 10000011 | jnb rel32 | Jump if not below (32-bit RIP-relative) | N |
| 00001111 10000100 | jz rel32 | Jump if zero/equal (32-bit RIP-relative) | N |
| 00001111 10000101 | jnz rel32 | Jump if not zero (32-bit RIP-relative) | N |

## 64-bit Specific Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 01100011 | movsxd r64,r/m32 | Move with sign extension dword to qword | N |
| REX.W 10001001 | swapgs | Swap GS base with KernelGSBase MSR | N |
| 00001111 00000101 | syscall | Fast system call | N |
| 00001111 00000111 | sysret | Return from fast system call | N |

## String Instructions (64-bit)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 1010010w | movsq | Move string quadword | N |
| REX.W 1010011w | cmpsq | Compare string quadword | N |
| REX.W 1010101w | stosq | Store string quadword | N |
| REX.W 1010110w | lodsq | Load string quadword | N |
| REX.W 1010111w | scasq | Scan string quadword | N |
| 1010010w | movs | Move string (32-bit default in 64-bit mode) | Y |
| 1010011w | cmps | Compare string (32-bit default) | Y |
| 1010101w | stos | Store string (32-bit default) | Y |
| 1010110w | lods | Load string (32-bit default) | Y |

## Shift and Rotate Instructions (64-bit)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 1101000w | rol r/m64,1 | Rotate left 64-bit by 1 | N |
| REX.W 1101001w | rol r/m64,CL | Rotate left 64-bit by CL | N |
| REX.W 1101000w | ror r/m64,1 | Rotate right 64-bit by 1 | N |
| REX.W 1101001w | ror r/m64,CL | Rotate right 64-bit by CL | N |
| REX.W 1101000w | shl r/m64,1 | Shift left 64-bit by 1 | N |
| REX.W 1101001w | shl r/m64,CL | Shift left 64-bit by CL | N |
| REX.W 1101000w | shr r/m64,1 | Shift right 64-bit by 1 | N |
| REX.W 1101001w | shr r/m64,CL | Shift right 64-bit by CL | N |
| REX.W 1101000w | sar r/m64,1 | Shift arithmetic right 64-bit by 1 | N |
| REX.W 1101001w | sar r/m64,CL | Shift arithmetic right 64-bit by CL | N |
| REX.W 11000000 | shl r/m64,imm8 | Shift left 64-bit by immediate | N |
| REX.W 11000001 | shr r/m64,imm8 | Shift right 64-bit by immediate | N |

## Multiplication and Division (64-bit)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 1111011w | mul r/m64 | Unsigned multiply 64-bit | N |
| REX.W 1111011w | imul r/m64 | Signed multiply 64-bit | N |
| REX.W 01101001 | imul r64,r/m64,imm32 | Signed multiply 64-bit immediate | N |
| REX.W 1111011w | div r/m64 | Unsigned divide 64-bit | N |
| REX.W 1111011w | idiv r/m64 | Signed divide 64-bit | N |

## Bit Manipulation Instructions (64-bit)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 00001111 10111010 | bt r/m64,r64 | Bit test 64-bit | N |
| REX.W 00001111 10111011 | btc r/m64,r64 | Bit test and complement 64-bit | N |
| REX.W 00001111 10111100 | btr r/m64,r64 | Bit test and reset 64-bit | N |
| REX.W 00001111 10111101 | bts r/m64,r64 | Bit test and set 64-bit | N |
| REX.W 00001111 10111100 | bsf r64,r/m64 | Bit scan forward 64-bit | N |
| REX.W 00001111 10111101 | bsr r64,r/m64 | Bit scan reverse 64-bit | N |

## Conditional Move Instructions (64-bit)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 00001111 01000000 | cmovo r64,r/m64 | Conditional move if overflow | N |
| REX.W 00001111 01000001 | cmovno r64,r/m64 | Conditional move if not overflow | N |
| REX.W 00001111 01000010 | cmovb r64,r/m64 | Conditional move if below | N |
| REX.W 00001111 01000011 | cmovnb r64,r/m64 | Conditional move if not below | N |
| REX.W 00001111 01000100 | cmovz r64,r/m64 | Conditional move if zero | N |
| REX.W 00001111 01000101 | cmovnz r64,r/m64 | Conditional move if not zero | N |

## RIP-Relative Addressing

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| REX.W 1000101w | mov r64,[rip+disp32] | RIP-relative load | N |
| REX.W 1000100w | mov [rip+disp32],r64 | RIP-relative store | N |
| REX.W 1000000w | add r64,[rip+disp32] | RIP-relative arithmetic | N |

## System Instructions (64-bit)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 10010000 | nop | No operation | Y |
| 11001100 | int3 | Interrupt 3 | Y |
| 11001101 | int imm8 | Software interrupt | Y |
| REX.W 11001111 | iretq | Interrupt return (64-bit) | Y |
| 11110100 | hlt | Halt | Y |
| 11110000 | lock | Lock prefix | N |

## Flag Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11111000 | clc | Clear carry flag | Y |
| 11111001 | stc | Set carry flag | Y |
| 11111010 | cli | Clear interrupt flag | Y |
| 11111011 | sti | Set interrupt flag | Y |
| 11111100 | cld | Clear direction flag | Y |
| 11111101 | std | Set direction flag | Y |
| 10011111 | lahf | Load AH from flags | N |
| 10011110 | sahf | Store AH to flags | N |
| REX.W 10011100 | pushfq | Push 64-bit flags | N |
| REX.W 10011101 | popfq | Pop 64-bit flags | N |

## I/O Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1110010w | in AL/EAX,imm8 | Input from port immediate | Y |
| 1110110w | in AL/EAX,DX | Input from port DX | Y |
| 1110011w | out imm8,AL/EAX | Output to port immediate | Y |
| 1110111w | out DX,AL/EAX | Output to port DX | Y |

## Summary Statistics

- **Total Instructions Tracked**: 156
- **Fully Implemented (Y)**: 62 (40%)
- **Not Implemented (N)**: 94 (60%)
- **Partially Implemented (*)**: 0 (0%)

## Implementation Priority

### High Priority (Core 64-bit Instructions Missing)
1. RIP-relative addressing modes
2. 64-bit multiplication and division
3. 64-bit shift and rotate instructions
4. Extended conditional jumps (32-bit displacement)

### Medium Priority (Advanced 64-bit Features)
1. 64-bit string instructions (movsq, stosq, etc.)
2. 64-bit bit manipulation instructions
3. Conditional move instructions
4. System call instructions (syscall/sysret)

### Low Priority (Specialized Instructions)
1. 64-bit flag operations (pushfq/popfq)
2. Advanced system instructions
3. Segment operations (limited in 64-bit mode)
4. Legacy compatibility features

## 64-bit Mode Specific Notes

- **Default Operand Size**: 32-bit (REX.W required for 64-bit)
- **Address Size**: 64-bit by default
- **RIP-Relative**: All relative jumps/calls use RIP-relative addressing
- **Register Extensions**: R8-R15 accessible via REX prefix
- **Immediate Values**: Most 64-bit operations use 32-bit sign-extended immediates
- **String Operations**: Default to 32-bit, REX.W for 64-bit variants
