format ElF
use32

; --- multiboot ---
MAGIC = 0x1BADB002
FLAGS = 0x03
CHECKSUM= -(MAGIC+FLAGS)

section 'multiboot'
align 4
  dd MAGIC
  dd FLAGS
  dd CHECKSUM

; ---entry point---
public _start
extrn kernel_main
section '.text'
_start:
    ; 1)  GDTR
    lgdt [gdt_descriptor]

    ; 2) CS
    jmp 0x08:.reload_cs
.reload_cs:
    mov ax, 0x10
    mov ds, ax
    mov es, ax
    mov fs, ax
    mov gs, ax
    mov ss, ax

    mov esp, stack_top ; stack

    push ebx
    push eax
    call kernel_main
.hang:
    cli
    hlt
    jmp .hang


section '.bss' writeable align 16
gdt_start:
  dq 0

  dw 0xFFFF, 0x0000
  db 0x00, 10011010b, 11001111b, 0x00

  dw 0xFFFF, 0x0000           ; 0x10: данные, base 0, limit 4 ГБ
  db 0x00, 10010010b, 11001111b, 0x00
gdt_end:

gdt_descriptor:
  dw gdt_end - gdt_start - 1
  dd gdt_start

stack_bottom:
  rb 16384
stack_top:
