#!/bin/bash

# Test script for xdebug file I/O operations
# Tests Load, Write, Name commands and memory operations

TEST_DIR="$(dirname "$0")"
XDEBUG_ROOT="$(cd "$TEST_DIR/../.." && pwd)"
XDEBUG="$XDEBUG_ROOT/bin/xdebug"
BINARIES_DIR="$TEST_DIR/../binaries"
TEMP_DIR="/tmp/xdebug_fileio_test_$$"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m' # No Color

# Test counters
TESTS_RUN=0
TESTS_PASSED=0
TESTS_FAILED=0

# Create temp directory
mkdir -p "$TEMP_DIR"

# Cleanup function
cleanup() {
    rm -rf "$TEMP_DIR"
}
trap cleanup EXIT

# Test function for file operations
test_file_operation() {
    local test_name="$1"
    local arch="$2"
    local commands="$3"
    local expected_pattern="$4"
    
    echo -n "Testing $test_name... "
    TESTS_RUN=$((TESTS_RUN + 1))
    
    # Create command file
    local cmd_file="$TEMP_DIR/commands.txt"
    echo -e "$commands" > "$cmd_file"
    
    # Run xdebug with commands
    local output
    output=$($XDEBUG --arch "$arch" < "$cmd_file" 2>&1)
    local exit_code=$?
    
    # Check if expected pattern is found
    if echo "$output" | grep -q "$expected_pattern"; then
        echo -e "${GREEN}PASSED${NC}"
        TESTS_PASSED=$((TESTS_PASSED + 1))
        return 0
    else
        echo -e "${RED}FAILED${NC}"
        echo "Expected pattern: $expected_pattern"
        echo "Actual output: $output"
        TESTS_FAILED=$((TESTS_FAILED + 1))
        return 1
    fi
}

echo "Running xdebug file I/O tests..."
echo "================================="

# Create test files
echo -e '\xb8\x01\x00\xcd\x21' > "$TEMP_DIR/test_input.bin"

# Test Name command
test_file_operation "Name command" "x86" "n $TEMP_DIR/test_input.bin\nq" "Filename set to:"

# Test Load command
test_file_operation "Load command" "x86" "n $TEMP_DIR/test_input.bin\nl\nq" "Loaded"

# Test memory dump after load
test_file_operation "Memory dump after load" "x86" "n $TEMP_DIR/test_input.bin\nl\nd 0\nq" "Memory dump"

# Test Write command
test_file_operation "Write command" "x86" "n $TEMP_DIR/test_output.bin\nw\nq" "No filename specified"

# Test Load and Write sequence
test_file_operation "Load and Write sequence" "x86" "n $TEMP_DIR/test_input.bin\nl\nn $TEMP_DIR/test_output.bin\nw\nq" "bytes to"

# Test Enter data command
test_file_operation "Enter data interactive" "x86" "e 100\n\nq" "Enter data at"

echo ""
echo "Testing memory operations..."
echo "============================"

# Test memory dump at different addresses
test_file_operation "Memory dump at address 0" "x86" "d 0\nq" "Memory dump from 0000"
test_file_operation "Memory dump at address 100" "x86" "d 100\nq" "Memory dump from 0100"

# Test unassemble command
test_file_operation "Unassemble command" "x86" "u 0\nq" "Disassembly from 0000"

echo ""
echo "Testing assembler functionality..."
echo "=================================="

# Test assembler with simple instructions
test_file_operation "Assembler - NOP instruction" "x86" "a 100\nnop\n\nq" "90  nop"
test_file_operation "Assembler - MOV instruction" "x86" "a 100\nmov al,42\n\nq" "B02A  mov al,42"
test_file_operation "Assembler - INT instruction" "x86" "a 100\nint 21\n\nq" "CD15  int 21"

# Summary
echo ""
echo "File I/O Test Summary:"
echo "====================="
echo "Tests run: $TESTS_RUN"
echo -e "Tests passed: ${GREEN}$TESTS_PASSED${NC}"
echo -e "Tests failed: ${RED}$TESTS_FAILED${NC}"

if [ $TESTS_FAILED -eq 0 ]; then
    echo -e "\n${GREEN}All file I/O tests passed!${NC}"
    exit 0
else
    echo -e "\n${RED}Some file I/O tests failed!${NC}"
    exit 1
fi
