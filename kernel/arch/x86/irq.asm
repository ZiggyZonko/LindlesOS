bits 32
global irq0
global irq1
global irq12
extern irq_handler

irq0:
    cli
    pushad

    push dword 0 ; dummy error code
    push dword 32 ; interrupt number

    call irq_handler

    add esp, 8
    popad
    sti
    iret

irq1:
    cli
    pushad

    push dword 0
    push dword 33

    call irq_handler

    add esp, 8
    popad
    sti
    iret

irq12:
    cli
    pushad

    push dword 0
    push dword 44

    call irq_handler

    add esp, 8
    popad
    sti
    iret