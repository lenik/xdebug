#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>
#include <unistd.h>
#include <strings.h>
#include "../include/xdebug.h"

static struct option long_options[] = {
    {"arch", required_argument, 0, 'a'},
    {"mode", required_argument, 0, 'm'},
    {"disasm", required_argument, 0, 'd'},
    {"file", required_argument, 0, 'f'},
    {"help", no_argument, 0, 'h'},
    {"version", no_argument, 0, 'v'},
    {0, 0, 0, 0}
};

static void print_usage(const char *program_name) {
    printf("Usage: %s [options]\n", program_name);
    printf("Options:\n");
    printf("  -a, --arch ARCH        Target architecture (x86, x86_64, arm, arm64, x86real, x86prot, x86long)\n");
    printf("  -m, --mode MODE        x86 processor mode (real, prot, long) - auto-detected if not specified\n");
    printf("  -d, --disasm FILE      Disassemble binary file\n");
    printf("  -f, --file FILE        Load binary file for debugging\n");
    printf("  -h, --help             Show this help message\n");
    printf("  -v, --version          Show version information\n");
    printf("\n");
    printf("Interactive mode:\n");
    printf("  If no file is specified, xdebug starts in interactive mode\n");
    printf("  Type '?' for help on available commands\n");
    printf("\n");
    printf("x86 Processor Modes:\n");
    printf("  real               16-bit real mode (8086 compatible)\n");
    printf("  prot               32-bit protected mode\n");
    printf("  long               64-bit long mode\n");
    printf("  Auto-detection uses host processor capabilities if no mode specified\n");
    printf("\nSupported architectures: x86, x86_64, arm, arm64\n");
    printf("\nExamples:\n");
    printf("  %s --arch x86_64 program.bin    # Debug x86_64 binary\n", program_name);
    printf("  %s --arch x86 --disasm prog.bin # Disassemble x86 binary\n", program_name);
    printf("  %s --arch arm --compile code.s  # Compile ARM assembly\n", program_name);
}


int main(int argc, char *argv[]) {
    int opt;
    arch_type_t arch = ARCH_UNKNOWN;
    char *disasm_file = NULL;
    char *compile_file = NULL;
    char *binary_file = NULL;
    debugger_state_t state;
    
    printf("xdebug - Multi-Architecture Portable Debugger\n");
    printf("Modeled after DOS debug.com with modern enhancements\n\n");
    
    char *x86_mode = NULL;
    
    while ((opt = getopt_long(argc, argv, "a:m:d:c:h", long_options, NULL)) != -1) {
        switch (opt) {
            case 'a':
                arch = parse_architecture(optarg);
                if (arch == ARCH_UNKNOWN) {
                    fprintf(stderr, "Error: Unknown architecture '%s'\n", optarg);
                    print_usage(argv[0]);
                    return 1;
                }
                break;
            case 'm':
                x86_mode = optarg;
                break;
            case 'd':
                disasm_file = optarg;
                break;
            case 'c':
                compile_file = optarg;
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }
    
    // Get binary file from remaining arguments
    if (optind < argc) {
        binary_file = argv[optind];
    }
    
    // Handle x86 mode selection and auto-detection
    if (x86_mode) {
        if (arch != ARCH_UNKNOWN && arch != ARCH_X86 && arch != ARCH_X86_64) {
            fprintf(stderr, "Error: --mode option only applies to x86 architectures\n");
            return 1;
        }
        
        // Parse x86 mode and override architecture
        if (strcasecmp(x86_mode, "real") == 0) {
            arch = ARCH_X86_REAL;
        } else if (strcasecmp(x86_mode, "prot") == 0) {
            arch = ARCH_X86_PROT;
        } else if (strcasecmp(x86_mode, "long") == 0) {
            arch = ARCH_X86_LONG;
        } else {
            fprintf(stderr, "Error: Unknown x86 mode '%s'. Valid modes: real, prot, long\n", x86_mode);
            return 1;
        }
    }
    
    // Auto-detect x86 mode if architecture is generic x86 or not specified
    if (arch == ARCH_UNKNOWN || arch == ARCH_X86 || arch == ARCH_X86_64) {
        arch_type_t detected_mode = get_default_x86_mode();
        
        if (arch == ARCH_UNKNOWN) {
            arch = detected_mode;
            printf("Auto-detected architecture: %s\n", arch_to_string(arch));
        } else if (arch == ARCH_X86 || arch == ARCH_X86_64) {
            // User specified generic x86, use detected mode
            if (detected_mode == ARCH_X86_LONG && arch == ARCH_X86_64) {
                arch = ARCH_X86_LONG;
            } else if (detected_mode == ARCH_X86_PROT && arch == ARCH_X86) {
                arch = ARCH_X86_PROT;
            } else {
                arch = detected_mode;
            }
            printf("Using x86 mode: %s\n", arch_to_string(arch));
        }
    }
    
    // Architecture validation
    if (arch == ARCH_UNKNOWN) {
        fprintf(stderr, "Error: Could not determine target architecture\n");
        print_usage(argv[0]);
        return 1;
    }
    
    printf("Target architecture: %s\n", arch_to_string(arch));
    
    // Initialize debugger state
    if (init_debugger(&state, arch) != 0) {
        fprintf(stderr, "Error: Failed to initialize debugger\n");
        return 1;
    }
    
    // Handle different modes of operation
    if (disasm_file) {
        // Disassembly mode
        printf("Disassembling: %s\n", disasm_file);
        if (load_binary(&state, disasm_file) != 0) {
            fprintf(stderr, "Error: Failed to load binary '%s'\n", disasm_file);
            cleanup_debugger(&state);
            return 1;
        }
        disassemble_memory(&state, 0, state.memory_size);
    } else if (compile_file) {
        // Compilation mode
        printf("Compiling: %s\n", compile_file);
        // TODO: Implement assembly compilation
        printf("Assembly compilation not yet implemented\n");
    } else if (binary_file) {
        // Debug mode
        printf("Loading binary: %s\n", binary_file);
        if (load_binary(&state, binary_file) != 0) {
            fprintf(stderr, "Error: Failed to load binary '%s'\n", binary_file);
            cleanup_debugger(&state);
            return 1;
        }
        printf("Entering interactive debug mode...\n");
        interactive_mode(&state);
    } else {
        // Interactive assembly mode
        printf("Entering interactive assembly mode...\n");
        interactive_mode(&state);
    }
    
    cleanup_debugger(&state);
    return 0;
}
