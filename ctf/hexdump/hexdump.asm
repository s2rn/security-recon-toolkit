section .bss
    buf resb 16
    outbuf resb 80

section .data
    hexchars db "0123456789abcdef"

section .text
global _start

_start:
    xor r12, r12

.read_loop:
    xor rax, rax
    xor rdi, rdi
    mov rsi, buf
    mov rdx, 16
    syscall

    cmp rax, 0
    jle .done

    mov rbx, outbuf
    mov r13, rax
    xor r14, r14

.byte_loop:
    movzx r15, byte [buf+r14]

    mov rcx, r15
    shr rcx, 4
    mov cl, [hexchars+rcx]
    mov [rbx], cl
    inc rbx

    mov rcx, r15
    and rcx, 0x0F
    mov cl, [hexchars+rcx]
    mov [rbx], cl
    inc rbx

    mov byte [rbx], ' '
    inc rbx

    inc r14
    cmp r14, r13
    jl .byte_loop

    mov byte [rbx], 10
    inc rbx

    mov rdx, rbx
    sub rdx, outbuf
    mov rax, 1
    mov rdi, 1
    mov rsi, outbuf
    syscall

    add r12, r13
    jmp .read_loop

.done:
    mov rax, 60
    xor rdi, rdi
    syscall
