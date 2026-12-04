CC = gcc
AS = nasm
LD = ld

CFLAGS = -m32 -ffreestanding -nostdlib -nostdinc -fno-builtin \
         -fno-stack-protector -fno-pie -fno-pic -nostartfiles \
         -nodefaultlibs -Wall -Wextra -Werror -std=gnu99 \
         -I drivers -c

ASFLAGS = -f elf32
LDFLAGS = -T source/link.ld -m elf_i386

C_OBJECTS = source/kmain.o \
            drivers/framebuffer.o \
            drivers/pic.o \
            drivers/interrupts.o \
            drivers/keyboard.o \
            drivers/input.o \
            drivers/terminal.o

ASM_OBJECTS = source/loader.o \
              drivers/io.o \
              drivers/interrupt_handlers.o \
              drivers/interrupt_asm.o \
              drivers/hardware_interrupt_enabler.o

OBJECTS = $(ASM_OBJECTS) $(C_OBJECTS)

.PHONY: all run clean

all: os.iso

source/loader.o: source/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

source/kmain.o: source/kmain.c
	$(CC) $(CFLAGS) $< -o $@

drivers/%.o: drivers/%.c
	$(CC) $(CFLAGS) $< -o $@

drivers/%.o: drivers/%.asm
	$(AS) $(ASFLAGS) $< -o $@

source/kernel.elf: $(OBJECTS) source/link.ld
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

os.iso: source/kernel.elf
	cp source/kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito \
	-no-emul-boot -boot-load-size 4 -A os \
	-input-charset utf8 -quiet -boot-info-table \
	-o os.iso iso

run: os.iso
	qemu-system-i386 -boot d -cdrom os.iso -m 32

clean:
	rm -f source/*.o drivers/*.o source/kernel.elf \
	iso/boot/kernel.elf os.iso logQ.txt
