#!/bin/bash

# Test x86 protected mode interactive functionality with stdin scripts
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XDEBUG_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
XDEBUG_BIN="$XDEBUG_DIR/bin/xdebug"

echo "Testing x86 protected mode interactive functionality..."

# Test 1: Interactive assembly in protected mode
echo "Test 1: Interactive assembly (x86 protected mode)"
cat << 'EOF' | $XDEBUG_BIN --mode prot 2>&1 | head -20
a 100
nop
mov eax,12345678
ret
int 80

d 100 110
q
EOF

echo -e "\n" | head -5

# Test 2: Memory operations in protected mode
echo "Test 2: Memory operations (x86 protected mode)"
cat << 'EOF' | $XDEBUG_BIN --mode prot 2>&1 | head -15
e 200 90 B8 78 56 34 12 C3
d 200 208
u 200 208
q
EOF

echo -e "\n" | head -5

# Test 3: Register examination in protected mode
echo "Test 3: Register examination (x86 protected mode)"
cat << 'EOF' | $XDEBUG_BIN --mode prot 2>&1 | head -10
r
q
EOF

echo -e "\n" | head -5

# Test 4: Assembly with 32-bit operands
echo "Test 4: Assembly with 32-bit operands (x86 protected mode)"
cat << 'EOF' | $XDEBUG_BIN --mode prot 2>&1 | head -15
a 300
mov eax,0x12345678
mov ebx,eax
add eax,ebx
ret

d 300 310
q
EOF

echo -e "\n" | head -5

echo "x86 protected mode interactive tests completed."
