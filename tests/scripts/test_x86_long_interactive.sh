#!/bin/bash

# Test x86 long mode interactive functionality with stdin scripts
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XDEBUG_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
XDEBUG_BIN="$XDEBUG_DIR/bin/xdebug"

echo "Testing x86 long mode interactive functionality..."

# Test 1: Interactive assembly in long mode
echo "Test 1: Interactive assembly (x86 long mode)"
cat << 'EOF' | $XDEBUG_BIN --mode long 2>&1 | head -20
a 100
nop
ret
int 80

d 100 110
q
EOF

echo -e "\n" | head -5

# Test 2: Memory operations in long mode
echo "Test 2: Memory operations (x86 long mode)"
cat << 'EOF' | $XDEBUG_BIN --mode long 2>&1 | head -15
e 200 90 C3 CD 50
d 200 208
u 200 208
q
EOF

echo -e "\n" | head -5

# Test 3: Register examination in long mode
echo "Test 3: Register examination (x86 long mode)"
cat << 'EOF' | $XDEBUG_BIN --mode long 2>&1 | head -10
r
q
EOF

echo -e "\n" | head -5

echo "x86 long mode interactive tests completed."
