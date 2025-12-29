# Architecture-specific test Makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2
INCLUDES = -I../../include
SRCDIR = ../../src
OBJDIR = obj
BINDIR = bin

# Architecture test directories
ARCH_DIRS = x86real x86prot x86long arm arm64

# Source files for linking
ARCH_SOURCES = $(SRCDIR)/arch/arch_common.c \
               $(SRCDIR)/arch/x86_real_disasm.c \
               $(SRCDIR)/arch/x86_prot_disasm.c \
               $(SRCDIR)/arch/x86_long_disasm.c \
               $(SRCDIR)/arch/arm_disasm.c \
               $(SRCDIR)/arch/arm64_disasm.c

ARCH_OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(ARCH_SOURCES))

# Create directories
$(OBJDIR):
	mkdir -p $(OBJDIR)/arch

$(BINDIR):
	mkdir -p $(BINDIR)

# Compile architecture sources
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Test targets for each architecture
.PHONY: all clean test-x86real test-x86prot test-x86long test-arm test-arm64

all: test-x86real test-x86prot test-x86long test-arm test-arm64

# x86 Real Mode Tests
test-x86real: $(BINDIR)/test_x86real_arithmetic $(BINDIR)/test_x86real_branching $(BINDIR)/test_x86real_memory $(BINDIR)/test_x86real_disasm_arithmetic
	@echo "Running x86 Real Mode Tests..."
	@$(BINDIR)/test_x86real_arithmetic
	@$(BINDIR)/test_x86real_branching
	@$(BINDIR)/test_x86real_memory
	@$(BINDIR)/test_x86real_disasm_arithmetic

$(BINDIR)/test_x86real_arithmetic: x86real/assembler/test_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

$(BINDIR)/test_x86real_branching: x86real/assembler/test_branching.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

$(BINDIR)/test_x86real_memory: x86real/assembler/test_memory.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

$(BINDIR)/test_x86real_disasm_arithmetic: x86real/disassembler/test_disasm_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

# x86 Protected Mode Tests
test-x86prot: $(BINDIR)/test_x86prot_arithmetic $(BINDIR)/test_x86prot_disasm_arithmetic
	@echo "Running x86 Protected Mode Tests..."
	@$(BINDIR)/test_x86prot_arithmetic
	@$(BINDIR)/test_x86prot_disasm_arithmetic

$(BINDIR)/test_x86prot_arithmetic: x86prot/assembler/test_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

$(BINDIR)/test_x86prot_disasm_arithmetic: x86prot/disassembler/test_disasm_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

# x86 Long Mode Tests
test-x86long: $(BINDIR)/test_x86long_arithmetic $(BINDIR)/test_x86long_disasm_arithmetic
	@echo "Running x86 Long Mode Tests..."
	@$(BINDIR)/test_x86long_arithmetic
	@$(BINDIR)/test_x86long_disasm_arithmetic

$(BINDIR)/test_x86long_arithmetic: x86long/assembler/test_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

$(BINDIR)/test_x86long_disasm_arithmetic: x86long/disassembler/test_disasm_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

# ARM Tests
test-arm: $(BINDIR)/test_arm_arithmetic $(BINDIR)/test_arm_disasm_arithmetic
	@echo "Running ARM Tests..."
	@$(BINDIR)/test_arm_arithmetic
	@$(BINDIR)/test_arm_disasm_arithmetic

$(BINDIR)/test_arm_arithmetic: arm/assembler/test_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

$(BINDIR)/test_arm_disasm_arithmetic: arm/disassembler/test_disasm_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

# ARM64 Tests
test-arm64: $(BINDIR)/test_arm64_arithmetic $(BINDIR)/test_arm64_disasm_arithmetic
	@echo "Running ARM64 Tests..."
	@$(BINDIR)/test_arm64_arithmetic
	@$(BINDIR)/test_arm64_disasm_arithmetic

$(BINDIR)/test_arm64_arithmetic: arm64/assembler/test_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

$(BINDIR)/test_arm64_disasm_arithmetic: arm64/disassembler/test_disasm_arithmetic.c $(ARCH_OBJECTS) | $(BINDIR)
	$(CC) $(CFLAGS) $(INCLUDES) $< $(ARCH_OBJECTS) -o $@

# Run all architecture tests
test-all: all
	@echo "=========================================="
	@echo "Running All Architecture-Specific Tests"
	@echo "=========================================="

clean:
	rm -rf $(OBJDIR) $(BINDIR)

.PHONY: all clean test-all $(addprefix test-,$(ARCH_DIRS))
