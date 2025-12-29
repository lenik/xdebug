CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g -O2
INCLUDES = -Iinclude
SRCDIR = src
OBJDIR = obj
BINDIR = bin

# Source files
SOURCES = $(wildcard $(SRCDIR)/*.c) $(wildcard $(SRCDIR)/arch/*.c)
OBJECTS = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SOURCES))
TARGET = $(BINDIR)/xdebug

# Default target
all: $(TARGET)

# Create directories if they don't exist
$(OBJDIR):
	mkdir -p $(OBJDIR) $(OBJDIR)/arch

$(BINDIR):
	mkdir -p $(BINDIR)

# Build target
$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CC) $(OBJECTS) -o $@

# Compile source files
$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

# Clean build artifacts
clean:
	rm -rf $(OBJDIR) $(BINDIR)

# Install (optional)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Uninstall (optional)
uninstall:
	rm -f /usr/local/bin/xdebug

# Test targets
test: $(TARGET)
	@echo "Running basic functionality test..."
	@echo "B8 01 00 00 00 CD 80" | xxd -r -p > test_input.bin
	@./$(TARGET) --arch x86_64 --disasm test_input.bin
	@rm -f test_input.bin

test-unit: tests/unit_tests
	@echo "Running unit tests..."
	@./tests/unit_tests

tests/unit_tests: tests/unit_tests.c $(OBJECTS)
	@mkdir -p tests
	$(CC) $(CFLAGS) $(INCLUDES) $< $(filter-out obj/main.o,$(OBJECTS)) -o $@

test-integration: $(TARGET)
	@echo "Running integration tests..."
	@cd tests/scripts && ./run_all_tests.sh

test-interactive: $(TARGET)
	@echo "Running interactive mode tests..."
	@cd tests/scripts && ./run_interactive_tests.sh

test-arch: $(TARGET)
	@echo "Running architecture-specific tests..."
	@cd tests/arch && $(MAKE) test-all

test-disasm: $(TARGET)
	@echo "Running disassembly tests..."
	@bash tests/scripts/test_disasm.sh

test-fileio: $(TARGET)
	@echo "Running file I/O tests..."
	@bash tests/scripts/test_fileio.sh

test-commands: $(TARGET)
	@echo "Running interactive command tests..."
	@bash tests/scripts/test_commands.sh

# Quick smoke test
test-quick: $(TARGET)
	@echo "Running quick smoke test..."
	@echo "Creating test binary..."
	@echo -e '\xb8\x01\x00\x00\x00\xcd\x80' > examples/test.bin
	./$(TARGET) --arch x86 --disasm examples/test.bin
	@echo "Quick test completed successfully!"

# Test with verbose output
test-verbose: $(TARGET)
	@echo "Running tests with verbose output..."
	@bash -x tests/scripts/run_all_tests.sh

# Debug build
debug: CFLAGS += -DDEBUG -g3
debug: $(TARGET)

# Release build
release: CFLAGS += -DNDEBUG -O3
release: clean $(TARGET)

.PHONY: all clean install uninstall test test-all test-unit test-disasm test-fileio test-commands test-quick test-verbose debug release
