section .text
    global _start
    _start:
        mov rax, 5
        mov rbx, 10

        cmp rax, rbx
        jle .rax_le_rbx

        sub rsp, 6

        mov rax, 1
        mov rdi, 1
        mov dword [rsp], "true"
        mov byte [rsp+4], 0xA
        mov rsi, rsp
        mov rdx, 5
        syscall

        jmp .rax_le_rbx_end

        .rax_le_rbx:
            mov rax, 1
            mov rdi, 1
            mov dword [rsp], "fals"
            mov word [rsp+4], 0xA65
            mov rsi, rsp
            mov rdx, 6
            syscall
        .rax_le_rbx_end:

        add rsp, 6
        mov rax, 60
        xor rdi, rdi
        syscall