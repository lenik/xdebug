#ifndef XDEBUG_H
#define XDEBUG_H

#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>

#define MAX_MEMORY_SIZE (1024 * 1024)  // 1MB default memory space
#define MAX_BREAKPOINTS 32
#define MAX_FILENAME_LEN 256
#define MAX_COMMAND_LEN 512

typedef enum {
    ARCH_X86,
    ARCH_X86_64,
    ARCH_ARM,
    ARCH_ARM64,
    ARCH_X86_REAL,    // 16-bit real mode
    ARCH_X86_PROT,    // 32-bit protected mode
    ARCH_X86_LONG,    // 64-bit long mode
    ARCH_UNKNOWN
} arch_type_t;

typedef enum {
    CMD_ASSEMBLE = 'A',
    CMD_DUMP = 'D',
    CMD_ENTER = 'E',
    CMD_GO = 'G',
    CMD_HEX = 'H',
    CMD_LOAD = 'L',
    CMD_NAME = 'N',
    CMD_QUIT = 'Q',
    CMD_REGISTER = 'R',
    CMD_PROCESS = 'P',
    CMD_TRACE = 'T',
    CMD_UNASSEMBLE = 'U',
    CMD_WRITE = 'W',
    CMD_HELP = '?'
} command_t;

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

// Function prototypes
int main(int argc, char *argv[]);
arch_type_t parse_architecture(const char *arch_str);
const char* arch_to_string(arch_type_t arch);

// Host detection functions
arch_type_t detect_host_x86_mode(void);
arch_type_t get_default_x86_mode(void);
int is_x86_mode_supported(arch_type_t mode);
const char* get_processor_info(void);

int init_debugger(debugger_state_t *state, arch_type_t arch);
void cleanup_debugger(debugger_state_t *state);
int load_binary(debugger_state_t *state, const char *filename);
int disassemble_memory(debugger_state_t *state, uint64_t start_addr, size_t length);
int interactive_mode(debugger_state_t *state);
int parse_command(debugger_state_t *state, const char *cmd_line);
void print_help(void);
void print_registers(debugger_state_t *state);
int set_breakpoint(debugger_state_t *state, uint64_t address);
int remove_breakpoint(debugger_state_t *state, uint64_t address);
void dump_memory(debugger_state_t *state, uint64_t start_addr, size_t length);
int write_memory_to_file(debugger_state_t *state, const char *filename, uint64_t start_addr, size_t length);
int load_file_to_memory(debugger_state_t *state, const char *filename, uint64_t addr);
int enter_data_interactive(debugger_state_t *state, uint64_t addr);
int assemble_instruction(debugger_state_t *state, uint64_t addr, const char *instruction);
int assemble_instruction_legacy(debugger_state_t *state, uint64_t addr, const char *instruction);
int interactive_assembler(debugger_state_t *state, uint64_t start_addr);

#endif // XDEBUG_H
