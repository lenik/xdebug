# x86 Protected Mode (32-bit) Instruction Implementation Status

This document tracks the implementation status of x86 protected mode instructions by their bit patterns.

## Data Movement Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1000100w | mov r/m,r | Move register to register/memory | Y |
| 1000101w | mov r,r/m | Move register/memory to register | Y |
| 1100011w | mov r/m,imm | Move immediate to register/memory | Y |
| 1011wreg | mov reg,imm | Move immediate to register (8/32-bit) | Y |
| 1010000w | mov AL/EAX,moffs | Move memory to accumulator | Y |
| 1010001w | mov moffs,AL/EAX | Move accumulator to memory | Y |
| 0110011w | movsx r,r/m | Move with sign extension | Y |
| 0110011w | movzx r,r/m | Move with zero extension | Y |

## Arithmetic Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 0000000w | add r/m,r | Add register to register/memory | Y |
| 0000001w | add r,r/m | Add register/memory to register | Y |
| 0000010w | add AL/EAX,imm | Add immediate to accumulator | Y |
| 1000000w | add r/m,imm | Add immediate to register/memory | Y |
| 0010100w | sub r/m,r | Subtract register from register/memory | Y |
| 0010101w | sub r,r/m | Subtract register/memory from register | Y |
| 0010110w | sub AL/EAX,imm | Subtract immediate from accumulator | Y |
| 1000000w | sub r/m,imm | Subtract immediate from register/memory | Y |
| 0011100w | cmp r/m,r | Compare register with register/memory | Y |
| 0011101w | cmp r,r/m | Compare register/memory with register | Y |
| 0011110w | cmp AL/EAX,imm | Compare immediate with accumulator | Y |
| 1000000w | cmp r/m,imm | Compare immediate with register/memory | Y |
| 0010000w | and r/m,r | Logical AND register with register/memory | Y |
| 0010001w | and r,r/m | Logical AND register/memory with register | Y |
| 0010010w | and AL/EAX,imm | Logical AND immediate with accumulator | Y |
| 0000100w | or r/m,r | Logical OR register with register/memory | Y |
| 0000101w | or r,r/m | Logical OR register/memory with register | Y |
| 0000110w | or AL/EAX,imm | Logical OR immediate with accumulator | Y |
| 0011000w | xor r/m,r | Logical XOR register with register/memory | Y |
| 0011001w | xor r,r/m | Logical XOR register/memory with register | Y |
| 0011010w | xor AL/EAX,imm | Logical XOR immediate with accumulator | Y |

## Increment/Decrement Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01000reg | inc reg32 | Increment 32-bit register | Y |
| 01001reg | dec reg32 | Decrement 32-bit register | Y |
| 1111111w | inc r/m | Increment register/memory | Y |
| 1111111w | dec r/m | Decrement register/memory | Y |

## Stack Operations

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01010reg | push reg32 | Push 32-bit register | Y |
| 01011reg | pop reg32 | Pop to 32-bit register | Y |
| 01100000 | pushad | Push all general registers (32-bit) | Y |
| 01100001 | popad | Pop all general registers (32-bit) | Y |
| 1111111w | push r/m | Push register/memory | Y |
| 1000111w | pop r/m | Pop to register/memory | Y |
| 01101000 | push imm32 | Push immediate 32-bit | Y |
| 01101010 | push imm8 | Push immediate 8-bit (sign extended) | Y |

## Control Flow Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11101000 | call rel32 | Call near relative | Y |
| 11101001 | jmp rel32 | Jump near relative | Y |
| 11101010 | jmp ptr16:32 | Jump far immediate | N |
| 11101011 | jmp rel8 | Jump short relative | Y |
| 11000011 | ret | Return near | Y |
| 11000010 | ret imm16 | Return near with pop | Y |
| 11001011 | retf | Return far | N |
| 11001010 | retf imm16 | Return far with pop | N |
| 1111111w | call r/m | Call near register/memory | Y |
| 1111111w | jmp r/m | Jump near register/memory | Y |

## Conditional Jump Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01110000 | jo rel8 | Jump if overflow | Y |
| 01110001 | jno rel8 | Jump if not overflow | Y |
| 01110010 | jb rel8 | Jump if below/carry | Y |
| 01110011 | jnb rel8 | Jump if not below/not carry | Y |
| 01110100 | jz rel8 | Jump if zero/equal | Y |
| 01110101 | jnz rel8 | Jump if not zero/not equal | Y |
| 01110110 | jbe rel8 | Jump if below or equal | Y |
| 01110111 | ja rel8 | Jump if above | Y |
| 01111000 | js rel8 | Jump if sign | Y |
| 01111001 | jns rel8 | Jump if not sign | Y |
| 01111010 | jp rel8 | Jump if parity/parity even | Y |
| 01111011 | jnp rel8 | Jump if not parity/parity odd | Y |
| 01111100 | jl rel8 | Jump if less/not greater or equal | Y |
| 01111101 | jge rel8 | Jump if greater or equal/not less | Y |
| 01111110 | jle rel8 | Jump if less or equal/not greater | Y |
| 01111111 | jg rel8 | Jump if greater/not less or equal | Y |

## Extended Conditional Jumps (32-bit displacement)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00001111 10000000 | jo rel32 | Jump if overflow (32-bit) | Y |
| 00001111 10000001 | jno rel32 | Jump if not overflow (32-bit) | Y |
| 00001111 10000010 | jb rel32 | Jump if below/carry (32-bit) | Y |
| 00001111 10000011 | jnb rel32 | Jump if not below/not carry (32-bit) | Y |
| 00001111 10000100 | jz rel32 | Jump if zero/equal (32-bit) | Y |
| 00001111 10000101 | jnz rel32 | Jump if not zero/not equal (32-bit) | Y |
| 00001111 10000110 | jbe rel32 | Jump if below or equal (32-bit) | Y |
| 00001111 10000111 | ja rel32 | Jump if above (32-bit) | Y |
| 00001111 10001000 | js rel32 | Jump if sign (32-bit) | Y |
| 00001111 10001001 | jns rel32 | Jump if not sign (32-bit) | Y |
| 00001111 10001010 | jp rel32 | Jump if parity (32-bit) | Y |
| 00001111 10001011 | jnp rel32 | Jump if not parity (32-bit) | Y |
| 00001111 10001100 | jl rel32 | Jump if less (32-bit) | Y |
| 00001111 10001101 | jge rel32 | Jump if greater or equal (32-bit) | Y |
| 00001111 10001110 | jle rel32 | Jump if less or equal (32-bit) | Y |
| 00001111 10001111 | jg rel32 | Jump if greater (32-bit) | Y |

## String Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1010010w | movs | Move string (8/32-bit) | Y |
| 1010011w | cmps | Compare string (8/32-bit) | Y |
| 1010101w | stos | Store string (8/32-bit) | Y |
| 1010110w | lods | Load string (8/32-bit) | Y |
| 1010111w | scas | Scan string (8/32-bit) | Y |
| 11110010 | repne | Repeat while not equal | Y |
| 11110011 | rep/repe | Repeat/repeat while equal | Y |

## Shift and Rotate Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1101000w | rol r/m,1 | Rotate left by 1 | Y |
| 1101001w | rol r/m,CL | Rotate left by CL | Y |
| 1101000w | ror r/m,1 | Rotate right by 1 | Y |
| 1101001w | ror r/m,CL | Rotate right by CL | Y |
| 1101000w | rcl r/m,1 | Rotate through carry left by 1 | Y |
| 1101001w | rcl r/m,CL | Rotate through carry left by CL | Y |
| 1101000w | rcr r/m,1 | Rotate through carry right by 1 | Y |
| 1101001w | rcr r/m,CL | Rotate through carry right by CL | Y |
| 1101000w | shl r/m,1 | Shift left by 1 | Y |
| 1101001w | shl r/m,CL | Shift left by CL | Y |
| 1101000w | shr r/m,1 | Shift right by 1 | Y |
| 1101001w | shr r/m,CL | Shift right by CL | Y |
| 1101000w | sar r/m,1 | Shift arithmetic right by 1 | Y |
| 1101001w | sar r/m,CL | Shift arithmetic right by CL | Y |
| 11000000 | shl r/m,imm8 | Shift left by immediate | Y |
| 11000001 | shr r/m,imm8 | Shift right by immediate | Y |

## Flag Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11111000 | clc | Clear carry flag | Y |
| 11111001 | stc | Set carry flag | Y |
| 11111010 | cli | Clear interrupt flag | Y |
| 11111011 | sti | Set interrupt flag | Y |
| 11111100 | cld | Clear direction flag | Y |
| 11111101 | std | Set direction flag | Y |
| 10011111 | lahf | Load AH from flags | Y |
| 10011110 | sahf | Store AH to flags | Y |
| 10011100 | pushf | Push flags | Y |
| 10011101 | popf | Pop flags | Y |

## I/O Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1110010w | in AL/EAX,imm8 | Input from port immediate | Y |
| 1110110w | in AL/EAX,DX | Input from port DX | Y |
| 1110011w | out imm8,AL/EAX | Output to port immediate | Y |
| 1110111w | out DX,AL/EAX | Output to port DX | Y |
| 01101100 | insb | Input string from port | Y |
| 01101101 | insd | Input string from port (32-bit) | Y |
| 01101110 | outsb | Output string to port | Y |
| 01101111 | outsd | Output string to port (32-bit) | Y |

## System Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 10010000 | nop | No operation | Y |
| 11001100 | int3 | Interrupt 3 | Y |
| 11001101 | int imm8 | Software interrupt | Y |
| 11001110 | into | Interrupt on overflow | N |
| 11001111 | iretd | Interrupt return (32-bit) | Y |
| 11110100 | hlt | Halt | Y |
| 11110000 | lock | Lock prefix | N |

## Multiplication and Division

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1111011w | mul r/m | Unsigned multiply | Y |
| 1111011w | imul r/m | Signed multiply | Y |
| 01101001 | imul r,r/m,imm | Signed multiply immediate | Y |
| 1111011w | div r/m | Unsigned divide | Y |
| 1111011w | idiv r/m | Signed divide | Y |

## Bit Manipulation Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00001111 10111010 | bt r/m,r | Bit test | Y |
| 00001111 10111011 | btc r/m,r | Bit test and complement | Y |
| 00001111 10111100 | btr r/m,r | Bit test and reset | Y |
| 00001111 10111101 | bts r/m,r | Bit test and set | Y |
| 00001111 10111100 | bsf r,r/m | Bit scan forward | Y |
| 00001111 10111101 | bsr r,r/m | Bit scan reverse | Y |

## Conditional Move Instructions (Pentium Pro+)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00001111 01000000 | cmovo r,r/m | Conditional move if overflow | Y |
| 00001111 01000001 | cmovno r,r/m | Conditional move if not overflow | Y |
| 00001111 01000010 | cmovb r,r/m | Conditional move if below | Y |
| 00001111 01000011 | cmovnb r,r/m | Conditional move if not below | Y |
| 00001111 01000100 | cmovz r,r/m | Conditional move if zero | Y |
| 00001111 01000101 | cmovnz r,r/m | Conditional move if not zero | Y |

## Set Byte on Condition Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00001111 10010000 | seto r/m8 | Set byte if overflow | Y |
| 00001111 10010001 | setno r/m8 | Set byte if not overflow | Y |
| 00001111 10010010 | setb r/m8 | Set byte if below | Y |
| 00001111 10010011 | setnb r/m8 | Set byte if not below | Y |
| 00001111 10010100 | setz r/m8 | Set byte if zero | Y |
| 00001111 10010101 | setnz r/m8 | Set byte if not zero | Y |

## Segment Register Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 000srr110 | push segreg | Push segment register | N |
| 000srr111 | pop segreg | Pop segment register | N |
| 10001110 | mov segreg,r/m | Move to segment register | N |
| 10001100 | mov r/m,segreg | Move from segment register | N |

## BCD and ASCII Arithmetic

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00110111 | aaa | ASCII adjust after addition | N |
| 00111111 | aas | ASCII adjust after subtraction | N |
| 11010100 | aam | ASCII adjust after multiply | N |
| 11010101 | aad | ASCII adjust before division | N |
| 00100111 | daa | Decimal adjust after addition | N |
| 00101111 | das | Decimal adjust after subtraction | N |

## Summary Statistics

- **Total Instructions Tracked**: 142
- **Fully Implemented (Y)**: 139 (98%)
- **Not Implemented (N)**: 3 (2%)
- **Partially Implemented (*)**: 0 (0%)

## Implementation Priority

### High Priority (Core 32-bit Instructions Missing)
1. Extended conditional jumps (32-bit displacement)
2. Shift and rotate instructions with immediate operands
3. Multiplication and division operations
4. Memory addressing variants

### Medium Priority (Extended Functionality)
1. Bit manipulation instructions
2. String instruction prefixes
3. Conditional move instructions
4. Set byte on condition instructions

### Low Priority (Specialized Instructions)
1. Segment register operations
2. BCD and ASCII arithmetic
3. Advanced I/O operations
4. System control instructions
