# ARM64 (AArch64) Instruction Implementation Status

This document tracks the implementation status of ARM64 instructions by their bit patterns.

## Data Processing - Immediate

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| sf0100010sh | add rd,rn,#imm12 | Add immediate | Y |
| sf1100010sh | sub rd,rn,#imm12 | Subtract immediate | Y |
| sf0110010sh | adds rd,rn,#imm12 | Add immediate, set flags | Y |
| sf1110010sh | subs rd,rn,#imm12 | Subtract immediate, set flags | Y |
| sf1110010sh | cmp rn,#imm12 | Compare immediate (SUBS alias) | Y |
| sf0010010sh | and rd,rn,#imm | Logical AND immediate | Y |
| sf1010010sh | orr rd,rn,#imm | Logical OR immediate | Y |
| sf1110010sh | eor rd,rn,#imm | Logical XOR immediate | Y |
| sf1110010sh | ands rd,rn,#imm | Logical AND immediate, set flags | Y |
| sf1010010sh | mov rd,#imm | Move immediate (ORR alias) | Y |

## Data Processing - Register

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| sf0001011000 | add rd,rn,rm | Add register | Y |
| sf1001011000 | sub rd,rn,rm | Subtract register | Y |
| sf0011011000 | adds rd,rn,rm | Add register, set flags | Y |
| sf1011011000 | subs rd,rn,rm | Subtract register, set flags | Y |
| sf1011011000 | cmp rn,rm | Compare register (SUBS alias) | Y |
| sf0001010000 | and rd,rn,rm | Logical AND register | Y |
| sf1001010000 | orr rd,rn,rm | Logical OR register | Y |
| sf1101010000 | eor rd,rn,rm | Logical XOR register | Y |
| sf1101010000 | ands rd,rn,rm | Logical AND register, set flags | Y |
| sf0001011000 | adc rd,rn,rm | Add with carry | Y |
| sf1001011000 | sbc rd,rn,rm | Subtract with carry | Y |
| sf0011011000 | adcs rd,rn,rm | Add with carry, set flags | Y |
| sf1011011000 | sbcs rd,rn,rm | Subtract with carry, set flags | Y |

## Data Processing - Shifted Register

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| sf0001011sss | add rd,rn,rm,shift | Add with shift | * |
| sf1001011sss | sub rd,rn,rm,shift | Subtract with shift | * |
| sf0001010sss | and rd,rn,rm,shift | AND with shift | * |
| sf1001010sss | orr rd,rn,rm,shift | OR with shift | * |
| sf1101010sss | eor rd,rn,rm,shift | XOR with shift | * |

## Multiply and Divide

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| sf0011011000 | madd rd,rn,rm,ra | Multiply-add | Y |
| sf1011011000 | msub rd,rn,rm,ra | Multiply-subtract | Y |
| sf0011011000 | mul rd,rn,rm | Multiply (MADD alias) | Y |
| sf1011011000 | mneg rd,rn,rm | Multiply-negate (MSUB alias) | Y |
| 10011010110 | smulh rd,rn,rm | Signed multiply high | N |
| 10011010110 | umulh rd,rn,rm | Unsigned multiply high | N |
| sf0011010110 | sdiv rd,rn,rm | Signed divide | N |
| sf0011010110 | udiv rd,rn,rm | Unsigned divide | N |

## Bitfield Operations

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| sf0100110N0 | sbfm rd,rn,#r,#s | Signed bitfield move | N |
| sf1100110N0 | ubfm rd,rn,#r,#s | Unsigned bitfield move | N |
| sf0100110N0 | asr rd,rn,#shift | Arithmetic shift right (SBFM alias) | N |
| sf1100110N0 | lsr rd,rn,#shift | Logical shift right (UBFM alias) | N |
| sf1100110N0 | lsl rd,rn,#shift | Logical shift left (UBFM alias) | Y |

## Extract

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| sf0100111N0 | extr rd,rn,rm,#lsb | Extract register | N |
| sf0100111N0 | ror rd,rn,#shift | Rotate right (EXTR alias) | N |

## Load/Store Register (Immediate)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| ss111001010 | ldr rt,[rn,#imm12] | Load register immediate | Y |
| ss111001000 | str rt,[rn,#imm12] | Store register immediate | Y |
| 00111001010 | ldrb rt,[rn,#imm12] | Load register byte immediate | Y |
| 00111001000 | strb rt,[rn,#imm12] | Store register byte immediate | Y |
| 01111001010 | ldrh rt,[rn,#imm12] | Load register halfword immediate | Y |
| 01111001000 | strh rt,[rn,#imm12] | Store register halfword immediate | Y |
| 10111001010 | ldrsw rt,[rn,#imm12] | Load register signed word immediate | Y |
| 00111001110 | ldrsb rt,[rn,#imm12] | Load register signed byte immediate | Y |
| 01111001110 | ldrsh rt,[rn,#imm12] | Load register signed halfword immediate | Y |

## Load/Store Register (Register)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| ss111000011 | ldr rt,[rn,rm,extend] | Load register with register offset | * |
| ss111000001 | str rt,[rn,rm,extend] | Store register with register offset | * |
| 00111000011 | ldrb rt,[rn,rm,extend] | Load byte with register offset | * |
| 00111000001 | strb rt,[rn,rm,extend] | Store byte with register offset | * |

## Load/Store Pair

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| ss1010001p1 | ldp rt1,rt2,[rn,#imm7] | Load pair immediate | Y |
| ss1010001p0 | stp rt1,rt2,[rn,#imm7] | Store pair immediate | Y |
| ss1010011p1 | ldp rt1,rt2,[rn,#imm7]! | Load pair pre-indexed | Y |
| ss1010011p0 | stp rt1,rt2,[rn,#imm7]! | Store pair pre-indexed | Y |
| ss1010010p1 | ldp rt1,rt2,[rn],#imm7 | Load pair post-indexed | Y |
| ss1010010p0 | stp rt1,rt2,[rn],#imm7 | Store pair post-indexed | Y |

## Unconditional Branch (Immediate)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 000101aaaaaa | b label | Branch | Y |
| 100101aaaaaa | bl label | Branch with link | Y |

## Conditional Branch (Immediate)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 01010100aaa0 | b.eq label | Branch if equal | Y |
| 01010100aaa1 | b.ne label | Branch if not equal | Y |
| 01010100aa10 | b.cs label | Branch if carry set | Y |
| 01010100aa11 | b.cc label | Branch if carry clear | Y |
| 01010100a100 | b.mi label | Branch if minus | Y |
| 01010100a101 | b.pl label | Branch if plus | Y |
| 01010100a110 | b.vs label | Branch if overflow set | Y |
| 01010100a111 | b.vc label | Branch if overflow clear | Y |
| 01010100100a | b.hi label | Branch if higher | Y |
| 01010100101a | b.ls label | Branch if lower or same | Y |
| 01010100110a | b.ge label | Branch if greater or equal | Y |
| 01010100111a | b.lt label | Branch if less than | Y |
| 01010101000a | b.gt label | Branch if greater than | Y |
| 01010101001a | b.le label | Branch if less or equal | Y |
| 01010101010a | b.al label | Branch always | Y |
| 01010101011a | b.nv label | Branch never | Y |

## Unconditional Branch (Register)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 1101011000011111000000 | br rn | Branch to register | Y |
| 1101011000111111000000 | blr rn | Branch with link to register | Y |
| 1101011001011111000000 | ret rn | Return to register | Y |
| 1101011001011111000000 | ret | Return (ret x30 alias) | Y |

## Compare and Branch

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| sf0110100aa | cbz rt,label | Compare and branch if zero | Y |
| sf0110101aa | cbnz rt,label | Compare and branch if not zero | Y |

## Test Bit and Branch

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| b0110110aaa | tbz rt,#bit,label | Test bit and branch if zero | Y |
| b0110111aaa | tbnz rt,#bit,label | Test bit and branch if not zero | Y |

## System Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11010101000 | nop | No operation | Y |
| 11010101000 | hint #imm | Hint instruction | N |
| 11010101000 | yield | Yield hint | N |
| 11010101000 | wfe | Wait for event | N |
| 11010101000 | wfi | Wait for interrupt | N |
| 11010101000 | sev | Send event | N |
| 11010101000 | sevl | Send event local | N |

## Barriers

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11010101000 | dsb option | Data synchronization barrier | N |
| 11010101000 | dmb option | Data memory barrier | N |
| 11010101000 | isb option | Instruction synchronization barrier | N |

## System Register Access

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11010101001 | mrs rt,sysreg | Move system register to general register | Y |
| 11010101000 | msr sysreg,rt | Move general register to system register | Y |

## SIMD and Floating Point - Scalar

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 00011110ss1 | fadd sd,sn,sm | Floating-point add (scalar) | Y |
| 00011110ss1 | fsub sd,sn,sm | Floating-point subtract (scalar) | Y |
| 00011110ss1 | fmul sd,sn,sm | Floating-point multiply (scalar) | Y |
| 00011110ss1 | fdiv sd,sn,sm | Floating-point divide (scalar) | Y |
| 00011110ss1 | fmax sd,sn,sm | Floating-point maximum (scalar) | N |
| 00011110ss1 | fmin sd,sn,sm | Floating-point minimum (scalar) | N |

## SIMD and Floating Point - Vector

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 0q001110ss1 | add vd.t,vn.t,vm.t | Vector add | Y |
| 0q101110ss1 | sub vd.t,vn.t,vm.t | Vector subtract | Y |
| 0q001110ss1 | mul vd.t,vn.t,vm.t | Vector multiply | Y |
| 0q001110ss1 | and vd.16b,vn.16b,vm.16b | Vector bitwise AND | N |
| 0q101110ss1 | orr vd.16b,vn.16b,vm.16b | Vector bitwise OR | N |
| 0q101110ss1 | eor vd.16b,vn.16b,vm.16b | Vector bitwise XOR | N |
| 0q001110ss1 | fadd vd.t,vn.t,vm.t | Vector floating-point add | Y |
| 0q101110ss1 | fsub vd.t,vn.t,vm.t | Vector floating-point subtract | Y |
| 0q101110ss1 | fmul vd.t,vn.t,vm.t | Vector floating-point multiply | Y |

## SIMD Load/Store

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 0q001100010 | ld1 {vt.t},[rn] | Load single structure | N |
| 0q001100000 | st1 {vt.t},[rn] | Store single structure | N |
| 0q001100110 | ld2 {vt.t,vt2.t},[rn] | Load two structures | N |
| 0q001100100 | st2 {vt.t,vt2.t},[rn] | Store two structures | N |
| 0q001101010 | ld3 {vt.t,vt2.t,vt3.t},[rn] | Load three structures | N |
| 0q001101000 | st3 {vt.t,vt2.t,vt3.t},[rn] | Store three structures | N |
| 0q001101110 | ld4 {vt.t,vt2.t,vt3.t,vt4.t},[rn] | Load four structures | N |
| 0q001101100 | st4 {vt.t,vt2.t,vt3.t,vt4.t},[rn] | Store four structures | N |

## Advanced SIMD (NEON) Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 0q001110ss1 | mla vd.t,vn.t,vm.t | Vector multiply-accumulate | Y |
| 0q101110ss1 | mls vd.t,vn.t,vm.t | Vector multiply-subtract | Y |
| 0q001110ss1 | smax vd.t,vn.t,vm.t | Vector signed maximum | N |
| 0q001110ss1 | smin vd.t,vn.t,vm.t | Vector signed minimum | N |
| 0q101110ss1 | umax vd.t,vn.t,vm.t | Vector unsigned maximum | N |
| 0q101110ss1 | umin vd.t,vn.t,vm.t | Vector unsigned minimum | N |

## Atomic Operations

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| ss111000001 | ldxr rt,[rn] | Load exclusive register | Y |
| ss111000000 | stxr ws,rt,[rn] | Store exclusive register | Y |
| ss111000011 | ldaxr rt,[rn] | Load acquire exclusive register | Y |
| ss111000010 | stlxr ws,rt,[rn] | Store release exclusive register | Y |

## Memory Ordering

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| ss111000101 | ldar rt,[rn] | Load acquire register | Y |
| ss111000100 | stlr rt,[rn] | Store release register | Y |

## Prefetch

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11111000100 | prfm prfop,[rn,#imm12] | Prefetch memory (immediate) | N |
| 11111000101 | prfm prfop,[rn,rm,extend] | Prefetch memory (register) | N |

## Exception Generation

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 11010100000 | svc #imm16 | Supervisor call | Y |
| 11010100001 | hvc #imm16 | Hypervisor call | Y |
| 11010100010 | smc #imm16 | Secure monitor call | Y |
| 11010100011 | brk #imm16 | Breakpoint | Y |

## Bit Field Legend

- **sf**: 0=32-bit, 1=64-bit operation
- **q**: 0=64-bit vector, 1=128-bit vector  
- **ss**: Size field for floating-point (00=single, 01=double)
- **sh**: Shift amount for immediate operations
- **N**: Bit width indicator
- **p**: Pre/post indexing bit
- **t**: Vector element type (.8b, .4h, .2s, .1d, etc.)

## Summary Statistics

- **Total Instructions Tracked**: 134
- **Fully Implemented (Y)**: 69 (51%)
- **Not Implemented (N)**: 59 (44%)
- **Partially Implemented (*)**: 6 (5%)

## Implementation Priority

### High Priority (Core AArch64 Instructions Missing)
1. Branch and return register instructions
2. Load/store pair instructions
3. Compare and branch instructions
4. System register access

### Medium Priority (SIMD/FP Extensions)
1. Advanced SIMD load/store multiple
2. Vector bitwise operations
3. Floating-point comparison and conversion
4. SIMD reduction operations

### Low Priority (Specialized Instructions)
1. Atomic and synchronization instructions
2. System control and barrier instructions
3. Exception generation instructions
4. Prefetch and cache control

## AArch64 Architecture Notes

- **64-bit Architecture**: Native 64-bit with 32-bit compatibility
- **31 General Registers**: X0-X30 (64-bit), W0-W30 (32-bit views)
- **32 SIMD/FP Registers**: V0-V31 (128-bit), with D/S/H/B views
- **No Conditional Execution**: Unlike ARM, most instructions cannot be conditional
- **Load/Store Architecture**: Only load/store instructions access memory
- **SIMD Integration**: Advanced SIMD (NEON) and floating-point integrated
- **Exception Levels**: EL0 (user), EL1 (kernel), EL2 (hypervisor), EL3 (secure)
- **Memory Model**: Relaxed memory ordering with explicit barriers
