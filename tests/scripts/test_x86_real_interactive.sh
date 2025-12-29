#!/bin/bash

# Test x86 real mode interactive functionality with stdin scripts
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XDEBUG_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
XDEBUG_BIN="$XDEBUG_DIR/bin/xdebug"

echo "Testing x86 real mode interactive functionality..."

# Test 1: Interactive assembly in real mode
echo "Test 1: Interactive assembly (x86 real mode)"
cat << 'EOF' | $XDEBUG_BIN --mode real 2>&1 | head -20
a 100
nop
mov ax,42
push ax
pop bx
ret
int 80

d 100 110
q
EOF

echo -e "\n" | head -5

# Test 2: Memory operations in real mode
echo "Test 2: Memory operations (x86 real mode)"
cat << 'EOF' | $XDEBUG_BIN --mode real 2>&1 | head -15
e 200 90 B8 2A 00 50 5B C3
d 200 208
u 200 208
q
EOF

echo -e "\n" | head -5

# Test 3: Register examination in real mode
echo "Test 3: Register examination (x86 real mode)"
cat << 'EOF' | $XDEBUG_BIN --mode real 2>&1 | head -10
r
q
EOF

echo -e "\n" | head -5

# Test 4: Help command in real mode
echo "Test 4: Help command (x86 real mode)"
cat << 'EOF' | $XDEBUG_BIN --mode real 2>&1 | head -15
?
q
EOF

echo -e "\n" | head -5

# Test 5: Breakpoint operations in real mode
echo "Test 5: Breakpoint operations (x86 real mode)"
cat << 'EOF' | $XDEBUG_BIN --mode real 2>&1 | head -15
bp 100
bp 200
bl
bc 100
bl
q
EOF

echo -e "\n" | head -5

echo "x86 real mode interactive tests completed."
