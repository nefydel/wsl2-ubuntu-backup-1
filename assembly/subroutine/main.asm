section .data
    num1 db 3
    num2 db 3

section .bss
    res resb 1

section .text
    global _start

_start:
    ; load bytes and zero-extend to 64-bit registers
    movzx rdi, byte [num1]
    movzx rsi, byte [num2]

    call add_nums         ; returns sum in rax

    ; convert low byte to ASCII and store one byte
    add al, '0'
    mov [res], al

    ; write(res, 1) -> syscall
    mov rax, 1            ; sys_write
    mov rdi, 1            ; fd = stdout
    lea rsi, [res]        ; address of buffer
    mov rdx, 1            ; number of bytes
    syscall

    ; exit
    mov rax, 60
    xor rdi, rdi
    syscall

add_nums:
    add rdi, rsi
    mov rax, rdi
    ret
