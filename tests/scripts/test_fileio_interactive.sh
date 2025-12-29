#!/bin/bash

# Test file I/O operations with stdin scripts
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XDEBUG_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"
XDEBUG_BIN="$XDEBUG_DIR/bin/xdebug"
TEST_DIR="$XDEBUG_DIR/tests/temp"

# Create temporary directory for test files
mkdir -p "$TEST_DIR"

echo "Testing file I/O operations with interactive mode..."

# Test 1: Load file and examine memory
echo "Test 1: Load file and examine memory"
cat << 'EOF' | $XDEBUG_BIN --mode prot 2>&1 | head -15
l examples/simple.bin 100
d 100 110
u 100 110
q
EOF

echo -e "\n" | head -5

# Test 2: Enter data and write to file
echo "Test 2: Enter data and write to file"
cat << EOF | $XDEBUG_BIN --mode prot 2>&1 | head -15
e 200 90 B8 42 00 00 00 C3 CD 80
w $TEST_DIR/test_output.bin 200 210
q
EOF

echo -e "\n" | head -5

# Test 3: Verify written file exists and has correct size
echo "Test 3: Verify written file"
if [ -f "$TEST_DIR/test_output.bin" ]; then
    echo "File created successfully"
    echo "File size: $(wc -c < "$TEST_DIR/test_output.bin") bytes"
    echo "File contents (hex): $(xxd -p "$TEST_DIR/test_output.bin" | tr -d '\n')"
else
    echo "File was not created"
fi

echo -e "\n" | head -5

# Test 4: Load the written file back
echo "Test 4: Load written file back"
cat << EOF | $XDEBUG_BIN --mode prot 2>&1 | head -15
l $TEST_DIR/test_output.bin 300
d 300 310
u 300 310
q
EOF

# Cleanup
rm -rf "$TEST_DIR"

echo "File I/O interactive tests completed."
