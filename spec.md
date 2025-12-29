### **xdebug Specification**

**xdebug** is a **multi-architecture, portable debugging tool** modeled after the **DOS `debug.com`** tool, with modern enhancements for assembly editing, disassembly, debugging, and program execution. It is **CLI-only** and supports disassembly, breakpoint setting, stepping through code, and dumping memory contents to files.

The tool supports **multiple architectures**, but the **debugging features** (such as program execution, breakpoints, stepping, and tracing) are architecture-specific and will only work if the architecture of the debugged program matches the host system. However, the **assembly editing** functions can be used with any architecture as long as the user specifies `--arch` to select the target architecture.

---

### **Key Features**

1. **Disassembly**: View machine code instructions in assembly language.
2. **ASM Editing**: Edit assembly code directly in the command line interface.
3. **Compilation**: Assemble edited code and compile it directly from the CLI.
4. **Debugging**:

   * Set and manage breakpoints.
   * Run programs and step through execution.
   * Trace program execution (view function calls, instructions, and memory changes).
   * Dump memory content to a file.
5. **Multi-Architecture Support**:

   * The user can select architecture using the `--arch` flag (e.g., `x86`, `x86_64`, `arm`, `riscv`).
   * Debugging features only work if the program's architecture matches the host.
   * ASM editing and compiling work across all architectures with the correct assembler support.
6. **Portable**: Designed to work across various platforms (Linux, Windows, macOS, etc.).

---

### **Usage Commands**

```bash
xdebug --arch <architecture> [command]
```

### **Command List:**

1. **disasm** - Disassemble the given binary into assembly code.

   ```bash
   $ xdebug --arch <arch> --disasm <binary>
   
   or 
   
   $ xdebug --arch <arch> <binary>
   u
   
   ```

2. **asm-edit** - Edit assembly code directly from the command line.

   ```bash
   $ xdebug --arch <arch>
   a
   ```

3. **asm-compile** - Compile assembly code into a binary.

   ```bash
   $ xdebug --arch <arch> -c/--compile <file.asm>
   ```

4. **debug** - Start debugging a binary with the selected architecture.

   ```bash
   $ xdebug --arch <arch> <binary>
   g <breakpoint>
   ```

5.  Key Commands
    Commands are generally one or two letters and can be entered in uppercase or lowercase. Typing ? at the prompt will display a list of available commands. 
    A (Assemble): Enters the assembler mode, allowing you to input x86 assembly code at a specified memory address.
    D (Dump): Displays a hexadecimal and ASCII dump of memory contents. Subsequent D commands display the next block of memory. You can specify a starting address (e.g., D 100).
    E (Enter): Enters data (bytes or strings) into memory starting at a specific address.
    G (Go): Executes the program currently in memory. You can set breakpoints at specific addresses to stop execution.
        The syntax for running to a breakpoint is:
        -G =start_address breakpoint_address
        Standard Usage: If you are already at the starting point of your code (e.g., CS:0100), just type G followed by the target address:
        -G 10B — Runs the program and stops immediately before executing the instruction at offset 10B.
        Specifying Start and Stop: To run from a specific point to a breakpoint:
        -G =100 10B — Starts execution at offset 100 and stops at 10B. 

    H (Hex): Performs hexadecimal arithmetic (addition and subtraction) on two specified values.
    L (Load): Loads a file or specific disk sectors into memory.
    N (Name): Specifies the filename for the L (Load) or W (Write) command.
    Q (Quit): Exits the DEBUG program.
    R (Register): Displays or modifies the contents of CPU registers and flags.
    P (process): Executes the entire function and stops at the next line in the current code.
    T (Trace): Executes a program one instruction at a time (single-steps), displaying the register state and the next instruction after each step.
    U (Unassemble): Disassembles (reverse assembles) machine code in a specified memory range into assembly instructions.
    W (Write): Writes the program or data currently in memory to a file specified by the N command. 

---

### **Architecture Support**

`xdebug` is designed to support multiple architectures, allowing users to specify the architecture for debugging or assembly editing with the `--arch` flag. Supported architectures may include but are not limited to:

* **x86 (32-bit)**
* **x86_64 (64-bit)**
* **ARM (32-bit, 64-bit)**

### **Example Workflow:**

#### **1. Disassembling a Binary**

To disassemble an x86_64 binary:

```bash
xdebug disasm myprogram.bin --arch x86_64
```

This will output the disassembled machine code into assembly instructions.

#### **2. Editing and Compiling Assembly Code**

To edit assembly code for ARM architecture:

```bash
xdebug asm-edit mycode.asm --arch arm
```

After editing, you can compile the assembly code:

```bash
xdebug asm-compile mycode.asm --arch arm
```

#### **3. Debugging**

To start debugging an x86_64 binary:

```bash
xdebug debug myprogram.bin --arch x86_64
```

In the debug session:

```bash
debug> g 0x00400000     # Set breakpoint at address 0x00400000 and run from current position
debug> p                # Step through the program
debug> t                # Trace the program execution
debug> u 0x00400000 +1000 # Dump memory starting at 0x00400000 to 0x00401000 (exclusive)
```

#### **4. Dumping Memory**

To dump 1000 (hex) bytes from memory starting at address `0x00400000`:

```bash
debug> u 0x00400000 +1000
```

---

### **Internal Architecture**

1. **Lexer & Parser**:

   * **xdebug** uses a **state machine-based lexer** to tokenize commands and assembly code.
   * The **parser** converts assembly code into an intermediate representation (IR) for analysis and manipulation.

2. **Disassembly Engine**:

   * The **disassembler** decodes machine code into assembly instructions based on the target architecture’s instruction set (e.g., x86, ARM, etc.).

3. **ASM Editor**:

   * The editor supports **basic line editing** and **syntax highlighting** for assembly instructions.
   * It integrates with the **assembler** to assemble and compile directly from the CLI.

4. **Debugger**:

   * **Execution control**: Start, step, trace, continue, and stop execution.
   * **Breakpoint handling**: Add and remove breakpoints at specific addresses or instructions.
   * **Memory dumping**: Dump the contents of memory regions to a file in binary format.

   The **debugger** uses the target architecture’s specific **debugging ABI** (e.g., gdb-style symbols for x86_64).

---

### **Target System Requirements**

1. **Multi-architecture Emulation**:

   * The program being debugged must match the host architecture for running and debugging (except when only using the editor or assembler).

2. **Cross-platform Support**:

   * **Linux, macOS, Windows**: Must be fully portable across these systems.
   * Requires tools for cross-architecture debugging (e.g., qemu-user for emulating different architectures in the case of cross-platform debugging).

3. **CLI Interface**:

   * Text-based interface, no graphical components.
   * Use of ANSI escape codes for interface coloring and text formatting where applicable.

---

### **Use Case Scenarios**

* **Embedded Development**: For debugging embedded applications on ARM, ESP32, or RISC-V systems, where native debuggers like GDB may not be ideal or available.
* **Low-Level System Development**: Disassemble and debug system binaries for analysis or modification.
* **Assembly Programming**: Edit, compile, and debug assembly code in a simplified, integrated environment.

---

### **Implementation Notes and Considerations**

* **Portability**: Designed with platform-independent C code to run on Linux, macOS, and Windows. May require **cross-compiling** for specific architectures (e.g., ARM, ESP32).
* **Cross-platform Debugging**: Uses **QEMU** or equivalent for emulating and debugging non-native binaries.
* **Assembly Syntax**: Support syntax specific to target architectures (e.g., AT&T vs Intel syntax for x86/x86_64).
* **Testing**: Regression testing using sample binaries across different architectures to ensure disassembler and debugger integrity.

---

### **Conclusion**

**xdebug** is a powerful, **multi-architecture portable CLI tool** for assembly language editing, disassembly, debugging, and binary execution, with a direct focus on simplicity and flexibility for low-level software development. It draws inspiration from **debug.com** (DOS) but is enhanced to support modern architectures, emulation, and multiple features for debugging and analysis.

Let me know if you need **example code** for specific backend implementations or **detailed architecture diagrams** for the tool.

