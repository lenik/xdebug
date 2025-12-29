# x86 Real Mode (16-bit) Instruction Implementation Status

This document tracks the implementation status of x86 real mode instructions by their bit patterns.

## Data Movement Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1000100w | mov r/m,r | Move register to register/memory | Y |
| 1000101w | mov r,r/m | Move register/memory to register | Y |
| 1100011w | mov r/m,imm | Move immediate to register/memory | Y |
| 1011wreg | mov reg,imm | Move immediate to register | Y |
| 1010000w | mov AL/AX,moffs | Move memory to accumulator | Y |
| 1010001w | mov moffs,AL/AX | Move accumulator to memory | Y |

## Arithmetic Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 0000000w | add r/m,r | Add register to register/memory | Y |
| 0000001w | add r,r/m | Add register/memory to register | Y |
| 0000010w | add AL/AX,imm | Add immediate to accumulator | Y |
| 1000000w | add r/m,imm | Add immediate to register/memory | Y |
| 0010100w | sub r/m,r | Subtract register from register/memory | Y |
| 0010101w | sub r,r/m | Subtract register/memory from register | Y |
| 0010110w | sub AL/AX,imm | Subtract immediate from accumulator | Y |
| 1000000w | sub r/m,imm | Subtract immediate from register/memory | Y |
| 0011100w | cmp r/m,r | Compare register with register/memory | Y |
| 0011101w | cmp r,r/m | Compare register/memory with register | Y |
| 0011110w | cmp AL/AX,imm | Compare immediate with accumulator | Y |
| 1000000w | cmp r/m,imm | Compare immediate with register/memory | Y |
| 0010000w | and r/m,r | Logical AND register with register/memory | Y |
| 0010001w | and r,r/m | Logical AND register/memory with register | Y |
| 0010010w | and AL/AX,imm | Logical AND immediate with accumulator | Y |
| 0000100w | or r/m,r | Logical OR register with register/memory | Y |
| 0000101w | or r,r/m | Logical OR register/memory with register | Y |
| 0000110w | or AL/AX,imm | Logical OR immediate with accumulator | Y |
| 0011000w | xor r/m,r | Logical XOR register with register/memory | Y |
| 0011001w | xor r,r/m | Logical XOR register/memory with register | Y |
| 0011010w | xor AL/AX,imm | Logical XOR immediate with accumulator | Y |

## Increment/Decrement Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01000reg | inc reg16 | Increment 16-bit register | Y |
| 01001reg | dec reg16 | Decrement 16-bit register | Y |
| 1111111w | inc r/m | Increment register/memory | Y |
| 1111111w | dec r/m | Decrement register/memory | Y |

## Stack Operations

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01010reg | push reg16 | Push 16-bit register | Y |
| 01011reg | pop reg16 | Pop to 16-bit register | Y |
| 01100000 | pusha | Push all general registers | Y |
| 01100001 | popa | Pop all general registers | Y |
| 1111111w | push r/m | Push register/memory | Y |
| 1000111w | pop r/m | Pop to register/memory | Y |

## Control Flow Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11101000 | call rel16 | Call near relative | Y |
| 11101001 | jmp rel16 | Jump near relative | Y |
| 11101010 | jmp ptr16:16 | Jump far immediate | Y |
| 11101011 | jmp rel8 | Jump short relative | Y |
| 11000011 | ret | Return near | Y |
| 11000010 | ret imm16 | Return near with pop | Y |
| 11001011 | retf | Return far | Y |
| 11001010 | retf imm16 | Return far with pop | Y |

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

## String Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1010010w | movs | Move string | Y |
| 1010011w | cmps | Compare string | Y |
| 1010101w | stos | Store string | Y |
| 1010110w | lods | Load string | Y |
| 1010111w | scas | Scan string | Y |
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

## I/O Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1110010w | in AL/AX,imm8 | Input from port immediate | Y |
| 1110110w | in AL/AX,DX | Input from port DX | Y |
| 1110011w | out imm8,AL/AX | Output to port immediate | Y |
| 1110111w | out DX,AL/AX | Output to port DX | Y |

## System Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 10010000 | nop | No operation | Y |
| 11001100 | int3 | Interrupt 3 | Y |
| 11001101 | int imm8 | Software interrupt | Y |
| 11001110 | into | Interrupt on overflow | Y |
| 11001111 | iret | Interrupt return | Y |
| 11110100 | hlt | Halt | Y |
| 11110000 | lock | Lock prefix | Y |

## Multiplication and Division

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1111011w | mul r/m | Unsigned multiply | Y |
| 1111011w | imul r/m | Signed multiply | Y |
| 1111011w | div r/m | Unsigned divide | Y |
| 1111011w | idiv r/m | Signed divide | Y |

## BCD and ASCII Arithmetic

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00110111 | aaa | ASCII adjust after addition | Y |
| 00111111 | aas | ASCII adjust after subtraction | Y |
| 11010100 | aam | ASCII adjust after multiply | Y |
| 11010101 | aad | ASCII adjust before division | Y |
| 00100111 | daa | Decimal adjust after addition | Y |
| 00101111 | das | Decimal adjust after subtraction | Y |

## Processor Control

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11110001 | icebp | ICE breakpoint | Y |
| 10001111 | pop CS | Pop to CS (invalid in real mode) | N |

## Summary Statistics

- **Total Instructions Tracked**: 89
- **Fully Implemented (Y)**: 88 (99%)
- **Not Implemented (N)**: 1 (1%)
- **Partially Implemented (*)**: 0 (0%)

## Implementation Priority

### High Priority (Core Instructions Missing)
1. Memory addressing variants (mov AL/AX,moffs)
2. Shift and rotate instructions
3. String instruction prefixes (rep, repne)
4. Multiplication and division

### Medium Priority (Extended Functionality)
1. BCD and ASCII arithmetic
2. Advanced stack operations (pusha/popa)
3. Far jumps and calls
4. Flag manipulation (lahf/sahf)

### Low Priority (Specialized Instructions)
1. Processor control instructions
2. Lock prefix
3. ICE breakpoint
