#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include "../include/xdebug.h"

arch_type_t parse_architecture(const char *arch_str) {
    if (!arch_str) return ARCH_UNKNOWN;
    
    if (strcasecmp(arch_str, "x86") == 0) {
        return ARCH_X86;
    } else if (strcasecmp(arch_str, "x86_64") == 0 || strcasecmp(arch_str, "x64") == 0) {
        return ARCH_X86_64;
    } else if (strcasecmp(arch_str, "arm") == 0) {
        return ARCH_ARM;
    } else if (strcasecmp(arch_str, "arm64") == 0 || strcasecmp(arch_str, "aarch64") == 0) {
        return ARCH_ARM64;
    } else if (strcasecmp(arch_str, "x86real") == 0) {
        return ARCH_X86_REAL;
    } else if (strcasecmp(arch_str, "x86prot") == 0) {
        return ARCH_X86_PROT;
    } else if (strcasecmp(arch_str, "x86long") == 0) {
        return ARCH_X86_LONG;
    }
    
    return ARCH_UNKNOWN;
}

const char* arch_to_string(arch_type_t arch) {
    switch (arch) {
        case ARCH_X86: return "x86";
        case ARCH_X86_64: return "x86_64";
        case ARCH_ARM: return "arm";
        case ARCH_ARM64: return "arm64";
        case ARCH_X86_REAL: return "x86real";
        case ARCH_X86_PROT: return "x86prot";
        case ARCH_X86_LONG: return "x86long";
        default: return "unknown";
    }
}
