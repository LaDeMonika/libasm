section .text
global ft_calloc
extern malloc
extern __errno_location

ft_calloc:
    mov     rax, rdi
    mul     rsi

    test    rdx, rdx
    jnz     .overflow

    sub     rsp, 8
    mov     [rsp], rax

    mov     rdi, rax
    call    malloc wrt ..plt

    test    rax, rax
    jz      .allocation_failed

    mov     rdx, rax
    mov     rcx, [rsp]

.zero:
    test    rcx, rcx
    jz      .done

    mov     byte [rdx], 0
    inc     rdx
    dec     rcx
    jmp     .zero

.done:
    add     rsp, 8
    ret

.allocation_failed:
    add     rsp, 8
    ret

.overflow:
    sub     rsp, 8
    call    __errno_location wrt ..plt
    mov     dword [rax], 12
    add     rsp, 8
    xor     eax, eax
    ret