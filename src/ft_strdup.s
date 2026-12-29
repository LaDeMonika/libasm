section .text
global ft_strdup
extern ft_strlen
extern malloc

ft_strdup:
    push    rbx

    mov     rbx, rdi
    call    ft_strlen

    inc     rax
    mov     rdi, rax

    call    malloc wrt ..plt

    test    rax, rax
    jz      .done

    mov     rdx, rax
    mov     rcx, rbx

.copy:
    mov     r8b, byte [rcx]
    mov     byte [rdx], r8b

    inc     rcx
    inc     rdx

    test    r8b, r8b
    jne     .copy

.done:
    pop     rbx
    ret