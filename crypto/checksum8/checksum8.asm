section .bss
    buf resb 4096

section .text
global _start

_start:
    xor r12, r12
    xor r13, r13

.read_loop:
    xor rax, rax
    xor rdi, rdi
    mov rsi, buf
    mov rdx, 4096
    syscall

    cmp rax, 0
    jle .done

    mov rcx, rax
    xor rbx, rbx
.byte_loop:
    movzx r14, byte [buf+rbx]
    add r12, r14
    and r12, 0xFF
    xor r13, r14
    and r13, 0xFF
    inc rbx
    dec rcx
    jnz .byte_loop

    jmp .read_loop

.done:
    mov rax, r12
    call print_hex_byte
    mov byte [hexout+2], ' '
    mov rax, r13
    call print_hex_byte_xor

    mov rax, 1
    mov rdi, 1
    mov rsi, msg_newline
    mov rdx, 1
    syscall

    mov rax, 60
    xor rdi, rdi
    syscall

print_hex_byte:
    mov rbx, rax
    shr rbx, 4
    and rbx, 0xF
    mov bl, [hexchars+rbx]
    mov [hexout], bl

    mov rbx, rax
    and rbx, 0xF
    mov bl, [hexchars+rbx]
    mov [hexout+1], bl

    mov rax, 1
    mov rdi, 1
    mov rsi, sum_label
    mov rdx, sum_label_len
    syscall

    mov rax, 1
    mov rdi, 1
    mov rsi, hexout
    mov rdx, 2
    syscall
    ret

print_hex_byte_xor:
    mov rbx, rax
    shr rbx, 4
    and rbx, 0xF
    mov bl, [hexchars+rbx]
    mov [hexout], bl

    mov rbx, rax
    and rbx, 0xF
    mov bl, [hexchars+rbx]
    mov [hexout+1], bl

    mov rax, 1
    mov rdi, 1
    mov rsi, xor_label
    mov rdx, xor_label_len
    syscall

    mov rax, 1
    mov rdi, 1
    mov rsi, hexout
    mov rdx, 2
    syscall
    ret

section .data
    hexchars db "0123456789abcdef"
    sum_label db "sum8=0x"
    sum_label_len equ $ - sum_label
    xor_label db "  xor8=0x"
    xor_label_len equ $ - xor_label
    msg_newline db 10

section .bss
    hexout resb 3
