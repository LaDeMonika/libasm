section .text
global ft_write
extern __errno_location

ft_write:
    mov     rax, 1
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