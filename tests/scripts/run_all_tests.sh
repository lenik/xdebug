#!/bin/bash

# Master test runner for xdebug
# Runs all test suites and provides comprehensive results

TEST_DIR="$(dirname "$0")"
XDEBUG_DIR="$(cd "$TEST_DIR/../.." && pwd)"

# Colors for output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Test suite results
TOTAL_SUITES=0
PASSED_SUITES=0
FAILED_SUITES=0

echo -e "${BLUE}xdebug Test Suite Runner${NC}"
echo "========================="
echo "Running comprehensive tests for xdebug..."
echo ""

# Change to xdebug directory
cd "$XDEBUG_DIR" || exit 1

# Build the project first
echo -e "${YELLOW}Building xdebug...${NC}"
if make clean && make; then
    echo -e "${GREEN}Build successful${NC}"
else
    echo -e "${RED}Build failed! Cannot run tests.${NC}"
    exit 1
fi
echo ""

# Function to run a test suite
run_test_suite() {
    local suite_name="$1"
    local script_path="$2"
    
    echo -e "${BLUE}Running $suite_name...${NC}"
    echo "$(printf '=%.0s' {1..50})"
    
    TOTAL_SUITES=$((TOTAL_SUITES + 1))
    
    if bash "$script_path"; then
        echo -e "${GREEN}✓ $suite_name PASSED${NC}"
        PASSED_SUITES=$((PASSED_SUITES + 1))
        echo ""
        return 0
    else
        echo -e "${RED}✗ $suite_name FAILED${NC}"
        FAILED_SUITES=$((FAILED_SUITES + 1))
        echo ""
        return 1
    fi
}

# Run all test suites
run_test_suite "Disassembly Tests" "tests/scripts/test_disasm.sh"
run_test_suite "File I/O Tests" "tests/scripts/test_fileio.sh"
run_test_suite "Interactive Command Tests" "tests/scripts/test_commands.sh"

# Final summary
echo -e "${BLUE}Overall Test Results${NC}"
echo "===================="
echo "Test suites run: $TOTAL_SUITES"
echo -e "Test suites passed: ${GREEN}$PASSED_SUITES${NC}"
echo -e "Test suites failed: ${RED}$FAILED_SUITES${NC}"

if [ $FAILED_SUITES -eq 0 ]; then
    echo ""
    echo -e "${GREEN}🎉 ALL TEST SUITES PASSED! 🎉${NC}"
    echo -e "${GREEN}xdebug is working correctly.${NC}"
    exit 0
else
    echo ""
    echo -e "${RED}❌ SOME TEST SUITES FAILED ❌${NC}"
    echo -e "${RED}Please check the failed tests above.${NC}"
    exit 1
fi
