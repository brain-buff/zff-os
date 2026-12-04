format ElF
use32

; --- multiboot ---
MAGIC = 0x1BADB002
FLAGS = 0x00
CHECKSUM= -(MAGIC+FLAGS)

section 'multiboot'
align 4
; align - выравнивает некст переменные так,
; чтобы их адресс был кратен 4, чтобы загрузчик их считал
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

    call kernel_main
.hang:
    cli
    hlt
    jmp .hang


section '.bss' writeable align 16
gdt_start:
  dq 0                        ; 0x00: нулевой

  dw 0xFFFF, 0x0000           ; 0x08: код, base 0, limit 4 ГБ
  db 0x00, 10011010b, 11001111b, 0x00

  dw 0xFFFF, 0x0000           ; 0x10: данные, base 0, limit 4 ГБ
  db 0x00, 10010010b, 11001111b, 0x00
gdt_end:

gdt_descriptor:
  dw gdt_end - gdt_start - 1
  dd gdt_start

stack_bottom:
; эти метки простые числа, которые линковщик
; высчитает на лету и будет подставлять вместо них конкретные адресс
  rb 16384
stack_top:
