section .data
  n dq 5

section .text
  global _start

_start:
  mov rdi, [n]
  call factorial

  mov rdi, rax
  mov rax, 60

  syscall

factorial:
  mov rax, 1
  cmp rdi, 1
  mov r10, rdi
  jg .loop
  ret

  .loop:
    dec r10
    imul rdi, r10
    mov rax, rdi
    cmp r10, 1 
    jg .loop
    ret
