#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>

// Include individual components instead of main header to avoid main() conflict
#include <stdint.h>
#include <stdbool.h>

#define MAX_MEMORY_SIZE (1024 * 1024)
#define MAX_BREAKPOINTS 32
#define MAX_FILENAME_LEN 256
#define MAX_COMMAND_LEN 512

typedef enum {
    ARCH_X86,
    ARCH_X86_64,
    ARCH_ARM,
    ARCH_ARM64,
    ARCH_UNKNOWN
} arch_type_t;

typedef struct {
    uint64_t address;
    bool enabled;
} breakpoint_t;

typedef struct {
    arch_type_t arch;
    uint8_t *memory;
    size_t memory_size;
    uint64_t current_address;
    uint64_t entry_point;
    breakpoint_t breakpoints[MAX_BREAKPOINTS];
    int num_breakpoints;
    char filename[MAX_FILENAME_LEN];
    bool running;
    bool trace_mode;
} debugger_state_t;

// Function prototypes we need for testing
arch_type_t parse_architecture(const char *arch_str);
const char* arch_to_string(arch_type_t arch);
int init_debugger(debugger_state_t *state, arch_type_t arch);
void cleanup_debugger(debugger_state_t *state);
int set_breakpoint(debugger_state_t *state, uint64_t address);
int remove_breakpoint(debugger_state_t *state, uint64_t address);
int assemble_instruction(debugger_state_t *state, uint64_t addr, const char *instruction);

// Simple unit test framework
#define TEST_ASSERT(condition, message) \
    do { \
        if (!(condition)) { \
            printf("FAIL: %s - %s\n", __func__, message); \
            return 0; \
        } \
    } while(0)

#define RUN_TEST(test_func) \
    do { \
        printf("Running %s... ", #test_func); \
        if (test_func()) { \
            printf("PASS\n"); \
            tests_passed++; \
        } else { \
            tests_failed++; \
        } \
        tests_run++; \
    } while(0)

static int tests_run = 0;
static int tests_passed = 0;
static int tests_failed = 0;

// Test architecture parsing
int test_parse_architecture() {
    TEST_ASSERT(parse_architecture("x86") == ARCH_X86, "x86 parsing failed");
    TEST_ASSERT(parse_architecture("x86_64") == ARCH_X86_64, "x86_64 parsing failed");
    TEST_ASSERT(parse_architecture("x64") == ARCH_X86_64, "x64 alias parsing failed");
    TEST_ASSERT(parse_architecture("arm") == ARCH_ARM, "arm parsing failed");
    TEST_ASSERT(parse_architecture("arm64") == ARCH_ARM64, "arm64 parsing failed");
    TEST_ASSERT(parse_architecture("aarch64") == ARCH_ARM64, "aarch64 alias parsing failed");
    TEST_ASSERT(parse_architecture("invalid") == ARCH_UNKNOWN, "invalid arch should return UNKNOWN");
    TEST_ASSERT(parse_architecture(NULL) == ARCH_UNKNOWN, "NULL arch should return UNKNOWN");
    return 1;
}

// Test architecture string conversion
int test_arch_to_string() {
    TEST_ASSERT(strcmp(arch_to_string(ARCH_X86), "x86") == 0, "x86 string conversion failed");
    TEST_ASSERT(strcmp(arch_to_string(ARCH_X86_64), "x86_64") == 0, "x86_64 string conversion failed");
    TEST_ASSERT(strcmp(arch_to_string(ARCH_ARM), "arm") == 0, "arm string conversion failed");
    TEST_ASSERT(strcmp(arch_to_string(ARCH_ARM64), "arm64") == 0, "arm64 string conversion failed");
    TEST_ASSERT(strcmp(arch_to_string(ARCH_UNKNOWN), "unknown") == 0, "unknown string conversion failed");
    return 1;
}

// Test debugger initialization
int test_debugger_init() {
    debugger_state_t state;
    
    TEST_ASSERT(init_debugger(&state, ARCH_X86) == 0, "debugger init failed");
    TEST_ASSERT(state.arch == ARCH_X86, "architecture not set correctly");
    TEST_ASSERT(state.memory != NULL, "memory not allocated");
    TEST_ASSERT(state.memory_size == MAX_MEMORY_SIZE, "memory size incorrect");
    TEST_ASSERT(state.current_address == 0x0100, "current address not set correctly");
    TEST_ASSERT(state.entry_point == 0x0100, "entry point not set correctly");
    TEST_ASSERT(state.num_breakpoints == 0, "breakpoint count should be zero");
    TEST_ASSERT(state.running == false, "running state should be false");
    TEST_ASSERT(state.trace_mode == false, "trace mode should be false");
    
    cleanup_debugger(&state);
    return 1;
}

// Test breakpoint management
int test_breakpoint_management() {
    debugger_state_t state;
    init_debugger(&state, ARCH_X86);
    
    // Test adding breakpoints
    TEST_ASSERT(set_breakpoint(&state, 0x1000) == 0, "failed to set breakpoint");
    TEST_ASSERT(state.num_breakpoints == 1, "breakpoint count incorrect");
    TEST_ASSERT(state.breakpoints[0].address == 0x1000, "breakpoint address incorrect");
    TEST_ASSERT(state.breakpoints[0].enabled == true, "breakpoint should be enabled");
    
    // Test adding multiple breakpoints
    TEST_ASSERT(set_breakpoint(&state, 0x2000) == 0, "failed to set second breakpoint");
    TEST_ASSERT(state.num_breakpoints == 2, "breakpoint count should be 2");
    
    // Test removing breakpoint
    TEST_ASSERT(remove_breakpoint(&state, 0x1000) == 0, "failed to remove breakpoint");
    TEST_ASSERT(state.num_breakpoints == 1, "breakpoint count should be 1 after removal");
    TEST_ASSERT(state.breakpoints[0].address == 0x2000, "remaining breakpoint address incorrect");
    
    // Test removing non-existent breakpoint
    TEST_ASSERT(remove_breakpoint(&state, 0x9999) == -1, "should fail to remove non-existent breakpoint");
    
    cleanup_debugger(&state);
    return 1;
}

// Test memory operations
int test_memory_operations() {
    debugger_state_t state;
    init_debugger(&state, ARCH_X86);
    
    // Test memory initialization
    TEST_ASSERT(state.memory[0] == 0, "memory should be initialized to zero");
    TEST_ASSERT(state.memory[100] == 0, "memory should be initialized to zero");
    
    // Test memory modification
    state.memory[0] = 0xB8;
    state.memory[1] = 0x01;
    state.memory[2] = 0x00;
    
    TEST_ASSERT(state.memory[0] == 0xB8, "memory write failed");
    TEST_ASSERT(state.memory[1] == 0x01, "memory write failed");
    TEST_ASSERT(state.memory[2] == 0x00, "memory write failed");
    
    cleanup_debugger(&state);
    return 1;
}

// Test assembler instruction parsing
int test_assembler_instruction() {
    debugger_state_t state;
    init_debugger(&state, ARCH_X86);
    
    // Test NOP instruction
    int bytes = assemble_instruction(&state, 0x100, "nop");
    TEST_ASSERT(bytes == 1, "NOP should assemble to 1 byte");
    TEST_ASSERT(state.memory[0x100] == 0x90, "NOP opcode should be 0x90");
    
    // Test MOV AL instruction
    bytes = assemble_instruction(&state, 0x101, "mov al,42");
    TEST_ASSERT(bytes == 2, "MOV AL should assemble to 2 bytes");
    TEST_ASSERT(state.memory[0x101] == 0xB0, "MOV AL opcode should be 0xB0");
    TEST_ASSERT(state.memory[0x102] == 0x42, "MOV AL operand should be 0x42");
    
    // Test RET instruction
    bytes = assemble_instruction(&state, 0x103, "ret");
    TEST_ASSERT(bytes == 1, "RET should assemble to 1 byte");
    TEST_ASSERT(state.memory[0x103] == 0xC3, "RET opcode should be 0xC3");
    
    // Test invalid instruction
    bytes = assemble_instruction(&state, 0x104, "invalid_instruction");
    TEST_ASSERT(bytes == -1, "Invalid instruction should return -1");
    
    cleanup_debugger(&state);
    return 1;
}

// Test error conditions
int test_error_conditions() {
    debugger_state_t state;
    
    // Test NULL pointer handling
    TEST_ASSERT(init_debugger(NULL, ARCH_X86) == -1, "should handle NULL state pointer");
    
    init_debugger(&state, ARCH_X86);
    
    // Test invalid breakpoint operations
    TEST_ASSERT(set_breakpoint(NULL, 0x1000) == -1, "should handle NULL state in set_breakpoint");
    TEST_ASSERT(remove_breakpoint(NULL, 0x1000) == -1, "should handle NULL state in remove_breakpoint");
    
    // Test invalid assembler input
    TEST_ASSERT(assemble_instruction(NULL, 0x100, "nop") == -1, "should handle NULL state in assembler");
    TEST_ASSERT(assemble_instruction(&state, 0x100, NULL) == -1, "should handle NULL instruction in assembler");
    TEST_ASSERT(assemble_instruction(&state, MAX_MEMORY_SIZE, "nop") == -1, "should handle out-of-bounds address");
    
    cleanup_debugger(&state);
    return 1;
}

int main() {
    printf("Running xdebug unit tests...\n");
    printf("============================\n");
    
    RUN_TEST(test_parse_architecture);
    RUN_TEST(test_arch_to_string);
    RUN_TEST(test_debugger_init);
    RUN_TEST(test_breakpoint_management);
    RUN_TEST(test_memory_operations);
    RUN_TEST(test_assembler_instruction);
    RUN_TEST(test_error_conditions);
    
    printf("\nUnit Test Summary:\n");
    printf("==================\n");
    printf("Tests run: %d\n", tests_run);
    printf("Tests passed: %d\n", tests_passed);
    printf("Tests failed: %d\n", tests_failed);
    
    if (tests_failed == 0) {
        printf("\n✓ All unit tests passed!\n");
        return 0;
    } else {
        printf("\n✗ Some unit tests failed!\n");
        return 1;
    }
}
