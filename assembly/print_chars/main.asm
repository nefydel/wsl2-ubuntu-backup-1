section .data
    msg db "Hello World"
    len equ $ - msg

section .text
    global _start
    _start:
        mov rdi, msg
        mov rsi, len
        call print_chars

        mov rax, 60
        xor rdi, rdi
        syscall

    print_chars:
        mov r8, rdi
        mov r9, rsi

        sub rsp, 2
        mov byte [rsp+1], 0xA

        xor rbx, rbx
        .loop_start:
            cmp rbx, r9
            jge .loop_end

            mov al, [r8 + rbx]
            mov byte [rsp], al

            mov rax, 1
            mov rdi, 1
            mov rsi, rsp
            mov rdx, 2
            syscall

            inc rbx
            jmp .loop_start
        .loop_end:
            add rsp, 2
            ret