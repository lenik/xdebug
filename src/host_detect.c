#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "../include/xdebug.h"

#ifdef __x86_64__
#include <cpuid.h>
#endif

// Detect the current host processor mode
arch_type_t detect_host_x86_mode(void) {
#ifdef __x86_64__
    // We're compiled for 64-bit, so we're definitely in long mode capable
    return ARCH_X86_LONG;
#elif defined(__i386__)
    // We're compiled for 32-bit x86
    // Check if we're running on a 64-bit capable processor
    unsigned int eax, ebx, ecx, edx;
    
    // Check for CPUID support
    if (__get_cpuid(0x80000001, &eax, &ebx, &ecx, &edx)) {
        // Check for Long Mode (bit 29 in EDX)
        if (edx & (1 << 29)) {
            // 64-bit capable but running in 32-bit mode
            return ARCH_X86_PROT;
        }
    }
    
    // Check if we're in protected mode vs real mode
    // In practice, if we're running a modern OS, we're in protected mode
    return ARCH_X86_PROT;
#else
    // Not x86 architecture
    return ARCH_UNKNOWN;
#endif
}

// Get default x86 mode based on host detection
arch_type_t get_default_x86_mode(void) {
    arch_type_t detected = detect_host_x86_mode();
    
    if (detected != ARCH_UNKNOWN) {
        printf("Detected host x86 mode: %s\n", arch_to_string(detected));
        return detected;
    }
    
    // Fallback to protected mode if detection fails
    printf("Could not detect host mode, defaulting to x86prot\n");
    return ARCH_X86_PROT;
}

// Check if the system supports a specific x86 mode
int is_x86_mode_supported(arch_type_t mode) {
    switch (mode) {
        case ARCH_X86_REAL:
            // Real mode is always supported for emulation/debugging
            return 1;
        case ARCH_X86_PROT:
            // Protected mode is supported on all modern x86 systems
            return 1;
        case ARCH_X86_LONG:
#ifdef __x86_64__
            return 1;
#else
            // Check if we're on a 64-bit capable processor
            unsigned int eax, ebx, ecx, edx;
            if (__get_cpuid(0x80000001, &eax, &ebx, &ecx, &edx)) {
                return (edx & (1 << 29)) != 0; // Long Mode bit
            }
            return 0;
#endif
        default:
            return 0;
    }
}

// Get processor information string
const char* get_processor_info(void) {
    static char cpu_info[256] = {0};
    
    if (cpu_info[0] == '\0') {
#ifdef __x86_64__
        unsigned int eax, ebx, ecx, edx;
        
        // Get vendor string
        if (__get_cpuid(0, &eax, &ebx, &ecx, &edx)) {
            snprintf(cpu_info, sizeof(cpu_info), "%.4s%.4s%.4s (64-bit capable)", 
                    (char*)&ebx, (char*)&edx, (char*)&ecx);
        } else {
            strcpy(cpu_info, "x86_64 processor");
        }
#elif defined(__i386__)
        strcpy(cpu_info, "x86 32-bit processor");
#else
        strcpy(cpu_info, "Unknown processor");
#endif
    }
    
    return cpu_info;
}
