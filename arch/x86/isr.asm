format ELF
section '.text' executable

public idt_load
idt_load:
    mov  eax, [esp+4]
    lidt [eax]
    ret

public isr_default
isr_default:
    cli
    hlt
    jmp  isr_default

public isr_kbd
isr_kbd:
    pusha
    push ds
    push es
    push fs
    push gs
    mov  ax, 0x10
    mov  ds, ax
    mov  es, ax
    mov  fs, ax
    mov  gs, ax
    call kbd_handler_c
    pop  gs
    pop  fs
    pop  es
    pop  ds
    popa
    iret

extrn kbd_handler_c
