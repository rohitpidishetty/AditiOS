AS = nasm
CC = gcc
LD = ld

ASFLAGS = -f elf32

CFLAGS = -m32 \
         -std=gnu99 \
         -ffreestanding \
         -O2 \
         -Wall \
         -Wextra \
         -fno-pie \
         -fno-stack-protector

LDFLAGS = -m elf_i386 \
          -T linker.ld \
          -nostdlib \
          -z max-page-size=0x1000

KERNEL = kernel.elf
ISO = AditiOS.iso

# Automatically discover kernel source files
KERNEL_C_SOURCES = $(shell find kernel -type f -name '*.c')
KERNEL_ASM_SOURCES = $(shell find kernel -type f -name '*.asm')

# Generate corresponding object files
KERNEL_C_OBJECTS = $(KERNEL_C_SOURCES:.c=.o)
KERNEL_ASM_OBJECTS = $(KERNEL_ASM_SOURCES:.asm=.o)

KERNEL_OBJECTS = $(KERNEL_C_OBJECTS) $(KERNEL_ASM_OBJECTS)

all: $(ISO)

# Boot assembly
boot.o: boot/boot.asm
	$(AS) $(ASFLAGS) $< -o $@

# Compile kernel C files
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Compile kernel NASM files
kernel/%.o: kernel/%.asm
	$(AS) $(ASFLAGS) $< -o $@

# Link kernel
$(KERNEL): boot.o $(KERNEL_OBJECTS) linker.ld
	$(LD) $(LDFLAGS) -o $@ boot.o $(KERNEL_OBJECTS)

# Create bootable ISO
$(ISO): $(KERNEL)
	mkdir -p isodir/boot/grub
	cp $(KERNEL) isodir/boot/kernel.elf
	cp grub/grub.cfg isodir/boot/grub/grub.cfg
	grub-mkrescue -o $(ISO) isodir

# Run in QEMU
run: $(ISO)
	qemu-system-i386 -cdrom $(ISO) -m 128M

# Verify Multiboot header
check: $(KERNEL)
	grub-file --is-x86-multiboot $(KERNEL)

# Clean generated files
clean:
	rm -rf *.o $(KERNEL) $(ISO) isodir
	find kernel -type f \( -name '*.o' \) -delete

.PHONY: all run check clean
