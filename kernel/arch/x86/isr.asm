bits 32

global isr0
global isr6
global isr13
global isr14
extern isr_handler

isr0:
    cli
    pushad
    push dword 0        ; err_code
    push dword 0        ; int_no
    call isr_handler
    add esp, 8
    popad
    sti
    iret

isr6:
    cli
    pushad
    push dword 0
    push dword 6
    call isr_handler
    add esp, 8
    popad
    sti
    iret

isr13:
    cli
    pushad
    push dword 13       ; int_no
    ; CPU already pushed err_code before this stub ran
    call isr_handler
    add esp, 4
    popad
    sti

isr14:
    cli
    pushad
    push dword 14        ; int_no
    call isr_handler
    add esp, 8
    popad
    sti
    iret

.hang:
    hlt
    jmp .hang
