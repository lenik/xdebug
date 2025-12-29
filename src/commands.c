#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "../include/xdebug.h"

void print_help(void) {
    printf("\nAvailable commands:\n");
    printf("A [address]     - Assemble instructions at address\n");
    printf("D [address]     - Dump memory contents (hex + ASCII)\n");
    printf("E address       - Enter data into memory\n");
    printf("G [=start] [bp] - Go (execute) with optional breakpoint\n");
    printf("H value1 value2 - Hex arithmetic (add/subtract)\n");
    printf("L [address]     - Load file into memory\n");
    printf("N filename      - Name file for Load/Write operations\n");
    printf("P               - Proceed (execute one instruction)\n");
    printf("Q               - Quit debugger\n");
    printf("R [register]    - Display/modify registers\n");
    printf("T [count]       - Trace (single step) instructions\n");
    printf("U [address]     - Unassemble (disassemble) memory\n");
    printf("W [address]     - Write memory to file\n");
    printf("?               - Display this help\n");
}

static uint64_t parse_hex_address(const char *str) {
    if (!str) return 0;
    
    // Skip whitespace
    while (isspace(*str)) str++;
    
    // Parse hex number (with or without 0x prefix)
    char *endptr;
    uint64_t addr = strtoull(str, &endptr, 16);
    
    return addr;
}

static void skip_whitespace(const char **str) {
    while (**str && isspace(**str)) {
        (*str)++;
    }
}

static const char* get_next_token(const char **str) {
    static char token[64];
    int i = 0;
    
    skip_whitespace(str);
    
    while (**str && !isspace(**str) && i < 63) {
        token[i++] = **str;
        (*str)++;
    }
    token[i] = '\0';
    
    return token;
}

int parse_command(debugger_state_t *state, const char *cmd_line) {
    if (!state || !cmd_line) {
        return -1;
    }
    
    // Skip leading whitespace
    while (isspace(*cmd_line)) cmd_line++;
    
    if (*cmd_line == '\0') {
        return 0; // Empty command
    }
    
    char cmd = toupper(*cmd_line);
    const char *args = cmd_line + 1;
    
    switch (cmd) {
        case 'A': {
            // Assemble command
            uint64_t addr = state->current_address;
            if (*args) {
                addr = parse_hex_address(args);
            }
            interactive_assembler(state, addr);
            break;
        }
        
        case 'D': {
            // Dump memory command
            uint64_t addr = state->current_address;
            size_t length = 128; // Default dump length
            
            if (*args) {
                addr = parse_hex_address(args);
            }
            
            dump_memory(state, addr, length);
            state->current_address = addr + length;
            break;
        }
        
        case 'E': {
            // Enter data command
            if (!*args) {
                printf("Usage: E address [byte1 byte2 ...]\n");
                break;
            }
            
            uint64_t addr = parse_hex_address(args);
            enter_data_interactive(state, addr);
            break;
        }
        
        case 'G': {
            // Go command
            const char *token_ptr = args;
            const char *token = get_next_token(&token_ptr);
            
            uint64_t start_addr = state->current_address;
            uint64_t bp_addr = 0;
            
            if (*token) {
                if (token[0] == '=') {
                    // Start address specified
                    start_addr = parse_hex_address(token + 1);
                    token = get_next_token(&token_ptr);
                }
                
                if (*token) {
                    bp_addr = parse_hex_address(token);
                    set_breakpoint(state, bp_addr);
                }
            }
            
            printf("Executing from %04lX", start_addr);
            if (bp_addr) {
                printf(" with breakpoint at %04lX", bp_addr);
            }
            printf(" (execution not yet implemented)\n");
            
            state->current_address = start_addr;
            break;
        }
        
        case 'H': {
            // Hex arithmetic command
            const char *token_ptr = args;
            const char *token1 = get_next_token(&token_ptr);
            const char *token2 = get_next_token(&token_ptr);
            
            if (*token1 && *token2) {
                uint64_t val1 = parse_hex_address(token1);
                uint64_t val2 = parse_hex_address(token2);
                printf("%04lX %04lX\n", val1 + val2, val1 - val2);
            } else {
                printf("Usage: H value1 value2\n");
            }
            break;
        }
        
        case 'L': {
            // Load command
            if (strlen(state->filename) == 0) {
                printf("No filename specified. Use N command first.\n");
                break;
            }
            
            uint64_t addr = 0x0100; // Default load address
            if (*args) {
                addr = parse_hex_address(args);
            }
            
            if (load_file_to_memory(state, state->filename, addr) == 0) {
                state->current_address = addr;
            }
            break;
        }
        
        case 'N': {
            // Name command
            skip_whitespace(&args);
            if (*args) {
                strncpy(state->filename, args, MAX_FILENAME_LEN - 1);
                state->filename[MAX_FILENAME_LEN - 1] = '\0';
                printf("Filename set to: %s\n", state->filename);
            } else {
                printf("Current filename: %s\n", state->filename);
            }
            break;
        }
        
        case 'P': {
            // Proceed command
            printf("Proceeding one instruction from %04lX (not yet implemented)\n", 
                   state->current_address);
            // TODO: Implement single instruction execution
            break;
        }
        
        case 'Q': {
            // Quit command
            printf("Exiting xdebug\n");
            return 1; // Signal to exit
        }
        
        case 'R': {
            // Register command
            if (*args) {
                skip_whitespace(&args);
                printf("Modifying register %s (not yet implemented)\n", args);
            } else {
                print_registers(state);
            }
            break;
        }
        
        case 'T': {
            // Trace command
            int count = 1;
            if (*args) {
                count = (int)parse_hex_address(args);
                if (count <= 0) count = 1;
            }
            
            printf("Tracing %d instruction(s) from %04lX (not yet implemented)\n", 
                   count, state->current_address);
            state->trace_mode = true;
            // TODO: Implement instruction tracing
            break;
        }
        
        case 'U': {
            // Unassemble command
            uint64_t addr = state->current_address;
            size_t length = 32; // Default disassembly length
            
            if (*args) {
                const char *token_ptr = args;
                const char *token1 = get_next_token(&token_ptr);
                const char *token2 = get_next_token(&token_ptr);
                
                addr = parse_hex_address(token1);
                
                if (*token2) {
                    if (token2[0] == '+') {
                        length = parse_hex_address(token2 + 1);
                    } else {
                        uint64_t end_addr = parse_hex_address(token2);
                        length = end_addr - addr;
                    }
                }
            }
            
            disassemble_memory(state, addr, length);
            state->current_address = addr + length;
            break;
        }
        
        case 'W': {
            // Write command
            if (strlen(state->filename) == 0) {
                printf("No filename specified. Use N command first.\n");
                break;
            }
            
            uint64_t addr = 0x0100; // Default write address
            size_t length = state->memory_size;
            
            if (*args) {
                addr = parse_hex_address(args);
            }
            
            write_memory_to_file(state, state->filename, addr, length);
            break;
        }
        
        case '?': {
            // Help command
            print_help();
            break;
        }
        
        default: {
            printf("Unknown command: %c\n", cmd);
            printf("Type ? for help\n");
            break;
        }
    }
    
    return 0;
}

int interactive_mode(debugger_state_t *state) {
    if (!state) {
        return -1;
    }
    
    char command_line[MAX_COMMAND_LEN];
    
    printf("\nEntering interactive mode. Type ? for help, Q to quit.\n");
    
    while (1) {
        printf("-%04lX> ", state->current_address);
        fflush(stdout);
        
        if (!fgets(command_line, sizeof(command_line), stdin)) {
            break; // EOF or error
        }
        
        // Remove trailing newline
        size_t len = strlen(command_line);
        if (len > 0 && command_line[len - 1] == '\n') {
            command_line[len - 1] = '\0';
        }
        
        int result = parse_command(state, command_line);
        if (result > 0) {
            break; // Exit requested
        } else if (result < 0) {
            printf("Command error\n");
        }
    }
    
    return 0;
}
