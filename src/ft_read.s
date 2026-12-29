section .text
global ft_read
extern __errno_location

ft_read:
    xor     rax, rax
    syscall

    cmp     rax, -4095
    jae     .error

    ret

.error:
    neg     eax

    sub     rsp, 8
    mov     [rsp], eax

    call    __errno_location wrt ..plt

    mov     ecx, [rsp]
    mov     [rax], ecx

    add     rsp, 8

    mov     rax, -1
    ret