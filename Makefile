ASM  = fasm
CC   = gcc
LD   = ld
QEMU = qemu-system-i386

CFLAGS = -m32 -std=gnu99 -ffreestanding -O2 \
         -Wall -Wextra \
         -fno-pic -fno-pie \
         -fno-stack-protector \
         -mno-sse -mno-mmx -mno-80387 \
         -fno-asynchronous-unwind-tables \
         -fno-tree-loop-distribute-patterns \
         -I. \
         -MMD -MP

LDFLAGS = -m elf_i386 -T linker.ld -nostdlib

KERNEL = mykernel.elf

OBJ = boot.o \
      arch/x86/idt.o \
      arch/x86/isr.o \
      arch/x86/pic.o \
      drivers/keyboard/keyboard.o \
      drivers/video/vga.o \
      kernel/events/event.o \
      kernel/events/event_queue.o \
      kernel/mm/pmm.o \
      kernel/mm/kmalloc.o \
      kernel/main.o

DEPS = $(OBJ:.o=.d)

all: $(KERNEL)

$(KERNEL): $(OBJ) linker.ld
	$(LD) $(LDFLAGS) -o $@ $(OBJ)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.asm
	$(ASM) $< $@

-include $(DEPS)

clean:
	rm -f $(OBJ) $(DEPS) $(KERNEL)

run: $(KERNEL)
	$(QEMU) -kernel $(KERNEL) -no-reboot -no-shutdown

debug: $(KERNEL)
	$(QEMU) -kernel $(KERNEL) -no-reboot -no-shutdown -d int,cpu_reset

.PHONY: all clean run debug
