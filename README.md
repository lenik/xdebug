# xdebug - Multi-Architecture Portable Debugger

**xdebug** is a multi-architecture, portable debugging tool modeled after the DOS `debug.com` tool, with modern enhancements for assembly editing, disassembly, debugging, and program execution.

## Features

- **Multi-Architecture Support**: x86, x86_64, ARM, ARM64
- **Disassembly**: View machine code instructions in assembly language
- **Assembly Editing**: Edit assembly code directly in the command line interface
- **Memory Management**: Load, dump, and manipulate binary data
- **Debugging**: Set breakpoints, step through code, trace execution
- **File I/O**: Load and save binary files
- **DOS debug.com Compatible**: Familiar command interface

## Building

```bash
make
```

## Usage

### Command Line Options

```bash
xdebug --arch <architecture> [options] [binary]
```

**Options:**
- `-a, --arch ARCH`: Target architecture (x86, x86_64, arm, arm64)
- `-d, --disasm FILE`: Disassemble binary file
- `-c, --compile FILE`: Compile assembly file (not yet implemented)
- `-h, --help`: Show help message

### Examples

**Disassemble a binary:**
```bash
xdebug --arch x86 --disasm program.bin
```

**Debug a binary interactively:**
```bash
xdebug --arch x86_64 program.bin
```

**Start interactive assembly mode:**
```bash
xdebug --arch x86
```

## Interactive Commands

Once in interactive mode, you can use these DOS debug.com compatible commands:

- **A [address]** - Assemble instructions at address
- **D [address]** - Dump memory contents (hex + ASCII)
- **E address** - Enter data into memory
- **G [=start] [bp]** - Go (execute) with optional breakpoint
- **H value1 value2** - Hex arithmetic (add/subtract)
- **L [address]** - Load file into memory
- **N filename** - Name file for Load/Write operations
- **P** - Proceed (execute one instruction)
- **Q** - Quit debugger
- **R [register]** - Display/modify registers
- **T [count]** - Trace (single step) instructions
- **U [address]** - Unassemble (disassemble) memory
- **W [address]** - Write memory to file
- **?** - Display help

## Example Session

```
$ xdebug --arch x86 examples/simple.bin
xdebug - Multi-Architecture Portable Debugger
Target architecture: x86
Loading binary: examples/simple.bin
Loaded 7 bytes from 'examples/simple.bin'
Entering interactive debug mode...

-0100> u 0
Disassembly from 0000 to 0020 (x86):
0000  B80100        mov ax,0001
0003  00            db      00
0005  CD80          int 80

-0100> d 0
Memory dump from 0000 to 007F:
0000  B8 01 00 00 00 CD 80 00  00 00 00 00 00 00 00 00  ........
0010  00 00 00 00 00 00 00 00  00 00 00 00 00 00 00 00  ................

-0100> a 10
Assembly mode at 0010. Enter instructions, empty line to exit:
0010  nop
0010  90  nop
0011  mov al,42
0011  B02A  mov al,42
0013  

-0100> q
Exiting xdebug
```

## Architecture Support

The tool supports multiple architectures:

- **x86 (32-bit)**: Full disassembly and assembly support
- **x86_64 (64-bit)**: Basic disassembly support
- **ARM (32-bit)**: Basic disassembly support
- **ARM64 (64-bit)**: Basic disassembly support

**Note**: Debugging features (program execution, breakpoints, stepping) are architecture-specific and only work if the program's architecture matches the host system. Assembly editing and disassembly work across all architectures.

## Files

- `src/main.c` - Main program and command line parsing
- `src/debugger.c` - Core debugger functionality and memory management
- `src/commands.c` - Interactive command parser
- `src/disasm.c` - Multi-architecture disassembly engine
- `src/assembler.c` - Simple x86 assembler
- `src/fileio.c` - File I/O operations
- `include/xdebug.h` - Main header file
- `examples/` - Sample programs for testing

## Building and Testing

```bash
# Build the project
make

# Clean build artifacts
make clean

# Test with sample programs
make test

# Debug build
make debug

# Release build
make release
```

## License

This project is provided as-is for educational and development purposes.
