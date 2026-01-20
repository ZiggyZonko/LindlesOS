[BITS 16]
[org 0x7c00]

String: db "Hello, Protected Mode!", 0

mov ax , 0x0e00
mov si, String

print:
    cmp al, 0
    je hang
    mov al, [si]
    int 0x10
    inc si
    jmp print

hang:
    jmp $

times 510-($-$$) db 0              
dw 0xaa55