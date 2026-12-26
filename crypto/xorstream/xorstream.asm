section .bss
    buf resb 4096

section .data
    key db 0

section .text
global _start

_start:
    mov rax, [rsp]
    cmp rax, 2
    jl .usage

    mov rsi, [rsp+16]
    mov al, [rsi]
    mov [key], al

.read_loop:
    xor rax, rax
    xor rdi, rdi
    mov rsi, buf
    mov rdx, 4096
    syscall

    cmp rax, 0
    jle .done

    mov rcx, rax
    mov rbx, 0
.xor_loop:
    mov dl, [buf+rbx]
    xor dl, [key]
    mov [buf+rbx], dl
    inc rbx
    dec rcx
    jnz .xor_loop

    mov rdx, rax
    mov rax, 1
    mov rdi, 1
    mov rsi, buf
    syscall

    jmp .read_loop

.done:
    mov rax, 60
    xor rdi, rdi
    syscall

.usage:
    mov rax, 1
    mov rdi, 2
    mov rsi, usage_msg
    mov rdx, usage_len
    syscall
    mov rax, 60
    mov rdi, 1
    syscall

section .rodata
usage_msg db "usage: xorstream <single-char-key> < input > output", 10
usage_len equ $ - usage_msg
