#!/bin/bash

# Test auto-detection functionality with stdin scripts
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XDEBUG_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
XDEBUG_BIN="$XDEBUG_DIR/bin/xdebug"

echo "Testing auto-detection functionality..."

# Test 1: Auto-detection with no architecture specified
echo "Test 1: Auto-detection with no architecture specified"
cat << 'EOF' | $XDEBUG_BIN 2>&1 | head -10
a 100
nop
ret

q
EOF

echo -e "\n" | head -5

# Test 2: Auto-detection with disassembly
echo "Test 2: Auto-detection with disassembly"
$XDEBUG_BIN --disasm examples/simple.bin 2>&1 | head -10

echo -e "\n" | head -5

# Test 3: Generic x86 architecture (should auto-detect mode)
echo "Test 3: Generic x86 architecture (should auto-detect mode)"
cat << 'EOF' | $XDEBUG_BIN --arch x86 2>&1 | head -10
a 100
nop
ret

q
EOF

echo -e "\n" | head -5

# Test 4: Generic x86_64 architecture (should auto-detect mode)
echo "Test 4: Generic x86_64 architecture (should auto-detect mode)"
cat << 'EOF' | $XDEBUG_BIN --arch x86_64 2>&1 | head -10
a 100
nop
ret

q
EOF

echo "Auto-detection tests completed."
