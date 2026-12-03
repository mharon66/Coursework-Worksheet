CC = gcc
AS = nasm
LD = ld

CFLAGS = -m32 -ffreestanding -nostdlib -nostdinc -fno-builtin \
         -fno-stack-protector -fno-pie -fno-pic -nostartfiles \
         -nodefaultlibs -Wall -Wextra -Werror -c

ASFLAGS = -f elf32
LDFLAGS = -T source/link.ld -m elf_i386

OBJECTS = source/loader.o source/kmain.o

.PHONY: all run clean

all: os.iso

source/loader.o: source/loader.asm
	$(AS) $(ASFLAGS) $< -o $@

source/kmain.o: source/kmain.c
	$(CC) $(CFLAGS) $< -o $@

source/kernel.elf: $(OBJECTS) source/link.ld
	$(LD) $(LDFLAGS) $(OBJECTS) -o $@

os.iso: source/kernel.elf
	cp source/kernel.elf iso/boot/kernel.elf
	genisoimage -R -b boot/grub/stage2_eltorito \
	-no-emul-boot -boot-load-size 4 -A os \
	-input-charset utf8 -quiet -boot-info-table \
	-o os.iso iso

run: os.iso
	qemu-system-i386 -nographic -boot d -cdrom os.iso \
	-m 32 -d cpu -D logQ.txt

clean:
	rm -f source/*.o source/kernel.elf iso/boot/kernel.elf os.iso logQ.txt
