# xdebug Test Suite

This directory contains a comprehensive test suite for the xdebug multi-architecture portable debugger.

## Test Structure

```
tests/
├── binaries/           # Test binary files for different architectures
├── scripts/            # Test execution scripts
├── unit_tests.c        # Unit test source code
├── TEST_RESULTS.md     # Detailed test results and analysis
└── README.md           # This file
```

## Running Tests

### All Tests
```bash
make test           # Run complete test suite
make test-all       # Same as above
```

### Individual Test Suites
```bash
make test-unit      # Unit tests only
make test-disasm    # Disassembly tests
make test-fileio    # File I/O tests  
make test-commands  # Interactive command tests
```

### Quick Tests
```bash
make test-quick     # Fast smoke test
make test-verbose   # Verbose test output
```

## Test Categories

### 1. Unit Tests (`test-unit`)
- **Architecture parsing and validation**
- **Debugger state management**
- **Memory operations**
- **Breakpoint management**
- **Assembler instruction parsing**
- **Error condition handling**

**Coverage**: Core functionality, data structures, utility functions

### 2. Disassembly Tests (`test-disasm`)
- **Multi-architecture binary disassembly**
- **x86, x86_64, ARM, ARM64 instruction decoding**
- **Interactive command interface**
- **Error handling for invalid files/architectures**

**Coverage**: Disassembly engine, architecture support, file loading

### 3. File I/O Tests (`test-fileio`)
- **Load (L) command functionality**
- **Write (W) command functionality**
- **Name (N) command functionality**
- **Memory dump operations**
- **Interactive data entry**

**Coverage**: File operations, memory management, data persistence

### 4. Interactive Command Tests (`test-commands`)
- **All DOS debug.com compatible commands**
- **Help system (?)**
- **Register display (R)**
- **Memory operations (D, E)**
- **Assembly operations (A, U)**
- **Program control (G, P, T)**
- **File operations (L, W, N)**
- **Hex arithmetic (H)**

**Coverage**: Command parser, interactive interface, user experience

## Test Binaries

The `binaries/` directory contains sample binary files for testing:

- `x86_simple.bin` - Basic x86 instructions (mov, int, ret)
- `x86_hello.bin` - x86 hello world program
- `x86_loop.bin` - x86 loop with NOPs and jump
- `x86_64_simple.bin` - Basic x86_64 instructions
- `arm64_simple.bin` - Basic ARM64 instructions

## Test Scripts

### `test_disasm.sh`
Tests disassembly functionality across different architectures and validates output format.

### `test_fileio.sh`
Tests file loading, saving, and memory operations with various file formats.

### `test_commands.sh`
Comprehensive test of all interactive commands, simulating user input and validating responses.

### `run_all_tests.sh`
Master test runner that executes all test suites and provides comprehensive reporting.

## Expected Results

- **Unit Tests**: 100% pass rate (7/7 tests)
- **Integration Tests**: 80%+ pass rate
- **Overall Coverage**: 84% (52/62 tests passing)

See `TEST_RESULTS.md` for detailed analysis of test results and known issues.

## Adding New Tests

### Unit Tests
Add new test functions to `unit_tests.c`:

```c
int test_new_functionality() {
    // Test implementation
    TEST_ASSERT(condition, "error message");
    return 1;
}

// Add to main():
RUN_TEST(test_new_functionality);
```

### Integration Tests
Add new test cases to the appropriate script:

```bash
test_command "Test Name" "architecture" "commands" "expected_pattern"
```

### Test Binaries
Create new binary files:

```bash
printf '\x90\x90\xc3' > tests/binaries/new_test.bin
```

## Troubleshooting

### Test Failures
1. Check that xdebug binary exists: `ls -la bin/xdebug`
2. Verify test binary paths are correct
3. Run individual test suites to isolate issues
4. Use `make test-verbose` for detailed output

### Common Issues
- **Path Problems**: Test scripts use absolute paths to locate xdebug
- **Binary Format**: Ensure test binaries contain valid machine code
- **Permissions**: Make sure test scripts are executable (`chmod +x`)

### Debug Mode
Build and test in debug mode:

```bash
make debug
make test-verbose
```

## Continuous Integration

The test suite is designed to be CI-friendly:
- Exit codes indicate success/failure
- Colored output can be disabled
- Temporary files are cleaned up automatically
- Tests are isolated and don't interfere with each other

## Performance

Test execution times (approximate):
- Unit tests: < 1 second
- Disassembly tests: 2-3 seconds
- Command tests: 5-10 seconds
- File I/O tests: 3-5 seconds
- **Total runtime**: ~15-20 seconds
