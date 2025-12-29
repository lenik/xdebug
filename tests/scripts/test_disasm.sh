#!/bin/bash

# Test script for xdebug disassembly functionality
# Tests various architectures and binary formats

TEST_DIR="$(dirname "$0")"
XDEBUG_ROOT="$(cd "$TEST_DIR/../.." && pwd)"
XDEBUG="$XDEBUG_ROOT/bin/xdebug"
BINARIES_DIR="$TEST_DIR/../binaries"
EXPECTED_DIR="$TEST_DIR/../expected"
TEMP_DIR="/tmp/xdebug_test_$$"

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

# Test function
run_test() {
    local test_name="$1"
    local arch="$2"
    local binary="$3"
    local expected_pattern="$4"
    
    echo -n "Testing $test_name... "
    TESTS_RUN=$((TESTS_RUN + 1))
    
    # Run xdebug and capture output
    local output
    output=$($XDEBUG --arch "$arch" --disasm "$BINARIES_DIR/$binary" 2>&1)
    local exit_code=$?
    
    # Check if command succeeded
    if [ $exit_code -ne 0 ]; then
        echo -e "${RED}FAILED${NC} (exit code: $exit_code)"
        echo "Output: $output"
        TESTS_FAILED=$((TESTS_FAILED + 1))
        return 1
    fi
    
    # Check if expected pattern is found
    if echo "$output" | grep -q "$expected_pattern"; then
        echo -e "${GREEN}PASSED${NC}"
        TESTS_PASSED=$((TESTS_PASSED + 1))
        return 0
    else
        echo -e "${RED}FAILED${NC} (pattern not found)"
        echo "Expected pattern: $expected_pattern"
        echo "Actual output: $output"
        TESTS_FAILED=$((TESTS_FAILED + 1))
        return 1
    fi
}

# Test interactive command functionality
test_interactive_commands() {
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

echo "Running xdebug disassembly tests..."
echo "===================================="

# Test x86 disassembly
run_test "x86 simple binary" "x86" "x86_simple.bin" "mov ax,"
run_test "x86 hello binary" "x86" "x86_hello.bin" "mov ax,"
run_test "x86 loop binary" "x86" "x86_loop.bin" "nop"

# Test x86_64 disassembly
run_test "x86_64 simple binary" "x86_64" "x86_64_simple.bin" "db"

# Test ARM64 disassembly
run_test "ARM64 simple binary" "arm64" "arm64_simple.bin" "dcd"

# Test interactive commands
echo ""
echo "Testing interactive commands..."
echo "==============================="

test_interactive_commands "Help command" "x86" "?\nq" "Available commands"
test_interactive_commands "Register display" "x86" "r\nq" "AX=0000"
test_interactive_commands "Hex arithmetic" "x86" "h 10 5\nq" "0015 000B"

# Test error conditions
echo ""
echo "Testing error conditions..."
echo "=========================="

echo -n "Testing invalid architecture... "
TESTS_RUN=$((TESTS_RUN + 1))
output=$($XDEBUG --arch "invalid" --disasm "$BINARIES_DIR/x86_simple.bin" 2>&1)
if echo "$output" | grep -q "Unknown architecture"; then
    echo -e "${GREEN}PASSED${NC}"
    TESTS_PASSED=$((TESTS_PASSED + 1))
else
    echo -e "${RED}FAILED${NC}"
    TESTS_FAILED=$((TESTS_FAILED + 1))
fi

echo -n "Testing missing file... "
TESTS_RUN=$((TESTS_RUN + 1))
output=$($XDEBUG --arch "x86" --disasm "nonexistent.bin" 2>&1)
if echo "$output" | grep -q "Cannot open file"; then
    echo -e "${GREEN}PASSED${NC}"
    TESTS_PASSED=$((TESTS_PASSED + 1))
else
    echo -e "${RED}FAILED${NC}"
    TESTS_FAILED=$((TESTS_FAILED + 1))
fi

# Summary
echo ""
echo "Test Summary:"
echo "============="
echo "Tests run: $TESTS_RUN"
echo -e "Tests passed: ${GREEN}$TESTS_PASSED${NC}"
echo -e "Tests failed: ${RED}$TESTS_FAILED${NC}"

if [ $TESTS_FAILED -eq 0 ]; then
    echo -e "\n${GREEN}All tests passed!${NC}"
    exit 0
else
    echo -e "\n${RED}Some tests failed!${NC}"
    exit 1
fi
