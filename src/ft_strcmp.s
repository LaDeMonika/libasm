section .text
global ft_strcmp

ft_strcmp:
.loop:
    movzx   eax, byte [rdi]
    movzx   edx, byte [rsi]

    cmp     eax, edx
    jne     .different

    test    eax, eax
    je      .equal

    inc     rdi
    inc     rsi
    jmp     .loop

.different:
    sub     eax, edx
    ret

.equal:
    xor     eax, eax
    ret