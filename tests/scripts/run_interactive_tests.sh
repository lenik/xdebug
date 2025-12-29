#!/bin/bash

# Master test runner for interactive mode stdin script tests
set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
XDEBUG_DIR="$(cd "$SCRIPT_DIR/../.." && pwd)"

echo "=========================================="
echo "xdebug Interactive Mode Test Suite"
echo "=========================================="
echo ""

# Track test results
TOTAL_TESTS=0
PASSED_TESTS=0
FAILED_TESTS=0

run_test() {
    local test_name="$1"
    local test_script="$2"
    
    echo "Running: $test_name"
    echo "----------------------------------------"
    
    TOTAL_TESTS=$((TOTAL_TESTS + 1))
    
    if [ -f "$test_script" ] && [ -x "$test_script" ]; then
        if "$test_script"; then
            echo "✓ PASSED: $test_name"
            PASSED_TESTS=$((PASSED_TESTS + 1))
        else
            echo "✗ FAILED: $test_name"
            FAILED_TESTS=$((FAILED_TESTS + 1))
        fi
    else
        echo "✗ FAILED: $test_name (script not found or not executable)"
        FAILED_TESTS=$((FAILED_TESTS + 1))
    fi
    
    echo ""
}

# Change to xdebug directory
cd "$XDEBUG_DIR"

# Ensure xdebug is built
if [ ! -f "bin/xdebug" ]; then
    echo "Building xdebug..."
    make clean && make
    echo ""
fi

# Run all interactive mode tests
run_test "x86 Real Mode Interactive Tests" "$SCRIPT_DIR/test_x86_real_interactive.sh"
run_test "x86 Protected Mode Interactive Tests" "$SCRIPT_DIR/test_x86_prot_interactive.sh"
run_test "x86 Long Mode Interactive Tests" "$SCRIPT_DIR/test_x86_long_interactive.sh"
run_test "Auto-Detection Tests" "$SCRIPT_DIR/test_auto_detection.sh"
run_test "File I/O Interactive Tests" "$SCRIPT_DIR/test_fileio_interactive.sh"

# Summary
echo "=========================================="
echo "Test Results Summary"
echo "=========================================="
echo "Total Tests:  $TOTAL_TESTS"
echo "Passed:       $PASSED_TESTS"
echo "Failed:       $FAILED_TESTS"
echo ""

if [ $FAILED_TESTS -eq 0 ]; then
    echo "🎉 All interactive mode tests passed!"
    exit 0
else
    echo "⚠️  Some tests failed. Check output above for details."
    exit 1
fi
