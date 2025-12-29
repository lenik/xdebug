# Simple x86 assembly program that prints "Hello World" and exits
# This is a basic example for testing the xdebug tool

.section .data
msg:    .ascii "Hello, World!\n"
msg_len = . - msg

.section .text
.global _start

_start:
    # Write system call
    mov $4, %eax        # sys_write
    mov $1, %ebx        # stdout
    mov $msg, %ecx      # message
    mov $msg_len, %edx  # message length
    int $0x80           # system call
    
    # Exit system call
    mov $1, %eax        # sys_exit
    mov $0, %ebx        # exit status
    int $0x80           # system call
