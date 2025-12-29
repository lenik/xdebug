#!/bin/bash

# Test script for xdebug interactive commands
# Tests all DOS debug.com compatible commands

TEST_DIR="$(dirname "$0")"
XDEBUG_ROOT="$(cd "$TEST_DIR/../.." && pwd)"
XDEBUG="$XDEBUG_ROOT/bin/xdebug"
TEMP_DIR="/tmp/xdebug_commands_test_$$"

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

# Test function for interactive commands
test_command() {
    local test_name="$1"
    local arch="$2"
    local commands="$3"
    local expected_pattern="$4"
    local timeout="$5"
    
    echo -n "Testing $test_name... "
    TESTS_RUN=$((TESTS_RUN + 1))
    
    # Create command file
    local cmd_file="$TEMP_DIR/commands.txt"
    echo -e "$commands" > "$cmd_file"
    
    # Run xdebug with commands and timeout
    local output
    if [ -n "$timeout" ]; then
        output=$(timeout "$timeout" $XDEBUG --arch "$arch" < "$cmd_file" 2>&1)
    else
        output=$($XDEBUG --arch "$arch" < "$cmd_file" 2>&1)
    fi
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

echo "Running xdebug interactive command tests..."
echo "==========================================="

# Test Help command
test_command "Help command (?)" "x86" "?\nq" "Available commands"

# Test Register command
test_command "Register display (R)" "x86" "r\nq" "AX=0000"
test_command "Register display x86_64 (R)" "x86_64" "r\nq" "RAX="
test_command "Register display ARM (R)" "arm" "r\nq" "R0="
test_command "Register display ARM64 (R)" "arm64" "r\nq" "X0="

# Test Hex arithmetic command
test_command "Hex arithmetic (H)" "x86" "h 10 5\nq" "0015 000B"
test_command "Hex arithmetic large numbers (H)" "x86" "h FF 1\nq" "0100 00FE"
test_command "Hex arithmetic zero (H)" "x86" "h 0 0\nq" "0000 0000"

# Test Memory dump command
test_command "Memory dump (D)" "x86" "d 0\nq" "Memory dump from 0000"
test_command "Memory dump at address (D)" "x86" "d 100\nq" "Memory dump from 0100"

# Test Unassemble command
test_command "Unassemble (U)" "x86" "u 0\nq" "Disassembly from 0000"
test_command "Unassemble at address (U)" "x86" "u 100\nq" "Disassembly from 0100"

# Test Name command
test_command "Name command (N)" "x86" "n testfile.bin\nq" "Filename set to: testfile.bin"
test_command "Name display (N)" "x86" "n\nq" "Current filename:"

# Test Enter data command
test_command "Enter data (E)" "x86" "e 100\n\nq" "Enter data at 0100"

# Test Assembler command
test_command "Assembler NOP (A)" "x86" "a 100\nnop\n\nq" "90  nop"
test_command "Assembler MOV (A)" "x86" "a 100\nmov al,42\n\nq" "B02A"
test_command "Assembler RET (A)" "x86" "a 100\nret\n\nq" "C3  ret"
test_command "Assembler INT (A)" "x86" "a 100\nint 21\n\nq" "CD15"

# Test Go command (should not execute, just parse)
test_command "Go command (G)" "x86" "g 100\nq" "Executing from 0100"
test_command "Go with breakpoint (G)" "x86" "g =100 200\nq" "breakpoint at 0200"

# Test Proceed command
test_command "Proceed command (P)" "x86" "p\nq" "Proceeding one instruction"

# Test Trace command
test_command "Trace command (T)" "x86" "t\nq" "Tracing 1 instruction"
test_command "Trace multiple (T)" "x86" "t 5\nq" "Tracing 5 instruction"

# Test Load/Write commands (without actual files)
test_command "Load without filename (L)" "x86" "l\nq" "No filename specified"
test_command "Write without filename (W)" "x86" "w\nq" "No filename specified"

echo ""
echo "Testing command error handling..."
echo "================================="

# Test invalid commands
test_command "Invalid command" "x86" "z\nq" "Unknown command"
test_command "Invalid hex in H command" "x86" "h xyz 123\nq" "0000 0000"

# Test assembler with invalid instructions
test_command "Invalid assembly instruction" "x86" "a 100\ninvalidinstruction\n\nq" "Unknown instruction"

echo ""
echo "Testing architecture-specific behavior..."
echo "========================================"

# Test different architectures
test_command "x86 architecture" "x86" "r\nq" "AX=0000"
test_command "x86_64 architecture" "x86_64" "r\nq" "RAX="
test_command "ARM architecture" "arm" "r\nq" "R0="
test_command "ARM64 architecture" "arm64" "r\nq" "X0="

# Summary
echo ""
echo "Command Test Summary:"
echo "===================="
echo "Tests run: $TESTS_RUN"
echo -e "Tests passed: ${GREEN}$TESTS_PASSED${NC}"
echo -e "Tests failed: ${RED}$TESTS_FAILED${NC}"

if [ $TESTS_FAILED -eq 0 ]; then
    echo -e "\n${GREEN}All command tests passed!${NC}"
    exit 0
else
    echo -e "\n${RED}Some command tests failed!${NC}"
    exit 1
fi
