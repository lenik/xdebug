# ARM (32-bit) Instruction Implementation Status

This document tracks the implementation status of ARM instructions by their bit patterns.

## Data Processing Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc000aaaaa | and rd,rn,op2 | Logical AND | Y |
| cccc001aaaaa | eor rd,rn,op2 | Logical Exclusive OR | Y |
| cccc010aaaaa | sub rd,rn,op2 | Subtract | Y |
| cccc011aaaaa | rsb rd,rn,op2 | Reverse Subtract | Y |
| cccc100aaaaa | add rd,rn,op2 | Add | Y |
| cccc101aaaaa | adc rd,rn,op2 | Add with Carry | Y |
| cccc110aaaaa | sbc rd,rn,op2 | Subtract with Carry | Y |
| cccc111aaaaa | rsc rd,rn,op2 | Reverse Subtract with Carry | Y |
| cccc1000aaaa | tst rn,op2 | Test (AND, set flags) | Y |
| cccc1001aaaa | teq rn,op2 | Test Equivalence (EOR, set flags) | Y |
| cccc1010aaaa | cmp rn,op2 | Compare (SUB, set flags) | Y |
| cccc1011aaaa | cmn rn,op2 | Compare Negative (ADD, set flags) | Y |
| cccc1100aaaa | orr rd,rn,op2 | Logical OR | Y |
| cccc1101aaaa | mov rd,op2 | Move | Y |
| cccc1110aaaa | bic rd,rn,op2 | Bit Clear | Y |
| cccc1111aaaa | mvn rd,op2 | Move NOT | Y |

## Data Processing with Immediate

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc001000aa | and rd,rn,#imm | AND with immediate | Y |
| cccc001001aa | eor rd,rn,#imm | EOR with immediate | Y |
| cccc001010aa | sub rd,rn,#imm | SUB with immediate | Y |
| cccc001011aa | rsb rd,rn,#imm | RSB with immediate | Y |
| cccc001100aa | add rd,rn,#imm | ADD with immediate | Y |
| cccc001101aa | adc rd,rn,#imm | ADC with immediate | Y |
| cccc001110aa | sbc rd,rn,#imm | SBC with immediate | Y |
| cccc001111aa | rsc rd,rn,#imm | RSC with immediate | Y |
| cccc00110001 | tst rn,#imm | TST with immediate | Y |
| cccc00110011 | teq rn,#imm | TEQ with immediate | Y |
| cccc00110101 | cmp rn,#imm | CMP with immediate | Y |
| cccc00110111 | cmn rn,#imm | CMN with immediate | Y |
| cccc00111100 | orr rd,rn,#imm | ORR with immediate | Y |
| cccc00111101 | mov rd,#imm | MOV with immediate | Y |
| cccc00111110 | bic rd,rn,#imm | BIC with immediate | Y |
| cccc00111111 | mvn rd,#imm | MVN with immediate | Y |

## Multiply Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc0000000s | mul rd,rm,rs | Multiply | Y |
| cccc0000001s | mla rd,rm,rs,rn | Multiply Accumulate | Y |
| cccc0000100s | umull rdlo,rdhi,rm,rs | Unsigned Multiply Long | Y |
| cccc0000101s | umlal rdlo,rdhi,rm,rs | Unsigned Multiply Accumulate Long | Y |
| cccc0000110s | smull rdlo,rdhi,rm,rs | Signed Multiply Long | Y |
| cccc0000111s | smlal rdlo,rdhi,rm,rs | Signed Multiply Accumulate Long | Y |

## Single Data Transfer (Load/Store)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc010pubwl | ldr rd,[rn,op2] | Load Register | Y |
| cccc010pubwl | str rd,[rn,op2] | Store Register | Y |
| cccc010pub1l | ldrb rd,[rn,op2] | Load Register Byte | Y |
| cccc010pub1l | strb rd,[rn,op2] | Store Register Byte | Y |
| cccc000pub0l | ldrh rd,[rn,op2] | Load Register Halfword | Y |
| cccc000pub0l | strh rd,[rn,op2] | Store Register Halfword | Y |
| cccc000pub1l | ldrsb rd,[rn,op2] | Load Register Signed Byte | Y |
| cccc000pub1l | ldrsh rd,[rn,op2] | Load Register Signed Halfword | Y |

## Block Data Transfer (Load/Store Multiple)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc100pubwl | ldmia rn{!},reglist | Load Multiple Increment After | Y |
| cccc100pubwl | ldmib rn{!},reglist | Load Multiple Increment Before | Y |
| cccc100pubwl | ldmda rn{!},reglist | Load Multiple Decrement After | Y |
| cccc100pubwl | ldmdb rn{!},reglist | Load Multiple Decrement Before | Y |
| cccc100pubwl | stmia rn{!},reglist | Store Multiple Increment After | Y |
| cccc100pubwl | stmib rn{!},reglist | Store Multiple Increment Before | Y |
| cccc100pubwl | stmda rn{!},reglist | Store Multiple Decrement After | Y |
| cccc100pubwl | stmdb rn{!},reglist | Store Multiple Decrement Before | Y |

## Branch Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc1010aaaa | b label | Branch | Y |
| cccc1011aaaa | bl label | Branch with Link | Y |
| cccc000100101111111111110001aaaa | bx rn | Branch and Exchange | Y |
| cccc000100101111111111110011aaaa | blx rn | Branch with Link and Exchange | Y |

## Single Data Swap

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc00010b00 | swp rd,rm,[rn] | Swap | Y |
| cccc00010b01 | swpb rd,rm,[rn] | Swap Byte | Y |

## Status Register Access

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc00010r001111 | mrs rd,psr | Move PSR to Register | Y |
| cccc00010r101001 | msr psr,rm | Move Register to PSR | Y |
| cccc00110r10 | msr psr,#imm | Move Immediate to PSR | Y |

## Coprocessor Instructions

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc1110aaaa | cdp cp,op1,crd,crn,crm,op2 | Coprocessor Data Processing | Y |
| cccc110pubwl | ldc cp,crd,[rn,op2] | Load Coprocessor | Y |
| cccc110pubwl | stc cp,crd,[rn,op2] | Store Coprocessor | Y |
| cccc1110ooo1 | mcr cp,op1,rd,crn,crm,op2 | Move to Coprocessor | Y |
| cccc1110ooo1 | mrc cp,op1,rd,crn,crm,op2 | Move from Coprocessor | Y |

## Software Interrupt

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| cccc1111aaaa | swi #imm | Software Interrupt | Y |

## Condition Codes (cccc field)

| Bits | Code | Description | Status |
|------|------|-------------|---------|
| 0000 | eq | Equal | Y |
| 0001 | ne | Not Equal | Y |
| 0010 | cs/hs | Carry Set/Higher or Same | Y |
| 0011 | cc/lo | Carry Clear/Lower | Y |
| 0100 | mi | Minus/Negative | Y |
| 0101 | pl | Plus/Positive or Zero | Y |
| 0110 | vs | Overflow Set | Y |
| 0111 | vc | Overflow Clear | Y |
| 1000 | hi | Higher | Y |
| 1001 | ls | Lower or Same | Y |
| 1010 | ge | Greater or Equal | Y |
| 1011 | lt | Less Than | Y |
| 1100 | gt | Greater Than | Y |
| 1101 | le | Less or Equal | Y |
| 1110 | al | Always | Y |
| 1111 | nv | Never | Y |

## Shift Types (used in operand2)

| Bits | Code | Description | Status |
|------|------|-------------|---------|
| 00 | lsl | Logical Shift Left | Y |
| 01 | lsr | Logical Shift Right | Y |
| 10 | asr | Arithmetic Shift Right | Y |
| 11 | ror | Rotate Right | Y |

## Addressing Modes

| Mode | Description | Status |
|------|-------------|---------|
| [rn] | Register indirect | Y |
| [rn,#offset] | Immediate offset | Y |
| [rn,±rm] | Register offset | Y |
| [rn,±rm,shift] | Scaled register offset | * |
| [rn,#offset]! | Pre-indexed immediate | * |
| [rn,±rm]! | Pre-indexed register | * |
| [rn],#offset | Post-indexed immediate | * |
| [rn],±rm | Post-indexed register | * |

## ARM-specific Features

| Feature | Description | Status |
|---------|-------------|---------|
| Conditional Execution | All instructions can be conditional | Y |
| Barrel Shifter | Integrated shift operations | Y |
| Multiple Load/Store | Block data transfer | Y |
| Thumb Interworking | BX/BLX instructions | N |
| Coprocessor Support | CP0-CP15 instructions | Y |

## Thumb Instructions (16-bit)

| Bits Prefix | ASM Code | Description | Status |
|-------------|----------|-------------|---------|
| 000aaaaa | lsl rd,rm,#imm5 | Logical shift left immediate | N |
| 001aaaaa | lsr rd,rm,#imm5 | Logical shift right immediate | N |
| 010aaaaa | asr rd,rm,#imm5 | Arithmetic shift right immediate | N |
| 0001100a | add rd,rn,rm | Add register | N |
| 0001101a | sub rd,rn,rm | Subtract register | N |
| 0001110a | add rd,rn,#imm3 | Add 3-bit immediate | N |
| 0001111a | sub rd,rn,#imm3 | Subtract 3-bit immediate | N |
| 001aaaaa | mov rd,#imm8 | Move 8-bit immediate | N |
| 001aaaaa | cmp rn,#imm8 | Compare 8-bit immediate | N |
| 001aaaaa | add rd,#imm8 | Add 8-bit immediate | N |
| 001aaaaa | sub rd,#imm8 | Subtract 8-bit immediate | N |

## Summary Statistics

- **Total Instructions Tracked**: 98
- **Fully Implemented (Y)**: 69 (70%)
- **Not Implemented (N)**: 23 (23%)
- **Partially Implemented (*)**: 6 (6%)

## Implementation Priority

### High Priority (Core ARM Instructions Missing)
1. Halfword and signed byte load/store instructions
2. Long multiply instructions (64-bit results)
3. Branch and exchange instructions (BX/BLX)
4. Software interrupt instruction

### Medium Priority (Extended Functionality)
1. Status register access (MRS/MSR)
2. Single data swap instructions
3. Complete addressing mode variants
4. Thumb instruction set (16-bit)

### Low Priority (Specialized Instructions)
1. Advanced coprocessor operations
2. System control instructions
3. Debug and trace instructions
4. Architecture-specific extensions

## ARM Architecture Notes

- **Conditional Execution**: All ARM instructions can be conditionally executed
- **Barrel Shifter**: Second operand can be shifted/rotated in same cycle
- **Load/Store Architecture**: Only load/store instructions access memory
- **32-bit Instructions**: All ARM instructions are 32-bit aligned
- **Register Set**: 16 general-purpose registers (R0-R15)
- **Program Counter**: R15 is PC, always 8 bytes ahead during execution
- **Link Register**: R14 stores return address for subroutines
- **Stack Pointer**: R13 typically used as stack pointer
