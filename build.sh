#!/bin/bash
set -e

BUILD=build
mkdir -p $BUILD

echo "Assembling bootloader"
nasm -f bin boot/boot.asm -o $BUILD/boot.bin

echo "Assembling kernel entry"
nasm -f elf32 kernel/kernel_entry.asm -o $BUILD/kernel_entry.o

echo "Assembling ISRs"
nasm -f elf32 kernel/arch/x86/isr.asm -o $BUILD/isr.o

echo "Assembling IRQs"
nasm -f elf32 kernel/arch/x86/irq.asm -o $BUILD/irq.o

# ---------------------------
# Compile kernel C files
# ---------------------------
echo "Compiling kernel.c"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
    -nostdlib -nostartfiles \
    -I kernel/include -I kernel/arch/x86 -I lib \
    -c kernel/kernel.c -o $BUILD/kernel.o

echo "Compiling ISR C handler"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 -I lib \
  -c kernel/arch/x86/isr.c -o $BUILD/isr_c.o

echo "Compiling IRQ C handler"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 -I lib \
  -c kernel/arch/x86/irq.c -o $BUILD/irq_c.o

echo "Compiling IDT"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 -I lib \
  -c kernel/arch/x86/idt.c -o $BUILD/idt.o

echo "Compiling CMOS"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 \
  -c kernel/arch/x86/cmos.c -o $BUILD/cmos.o

echo "Compiling vga.c"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
    -nostdlib -nostartfiles \
    -I kernel/include -I kernel/arch/x86 -I lib \
    -c lib/vga.c -o $BUILD/vga.o

echo "Compiling RTC"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 \
  -c kernel/arch/x86/rtc.c -o $BUILD/rtc.o

echo "Compiling Drivers ~ Mouse + Keyboard"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 -I lib \
  -c kernel/drivers/keyboard.c -o $BUILD/keyboard.o

i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 -I lib \
  -c kernel/drivers/mouse.c -o $BUILD/mouse.o

i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 -I lib \
  -c kernel/drivers/ps2.c -o $BUILD/ps2.o
  
echo "Compiling i8259 PIC"
i686-elf-gcc -m32 -ffreestanding -fno-stack-protector -fno-pic \
  -nostdlib -nostartfiles \
  -I kernel/include -I kernel/arch/x86 \
  -c kernel/arch/x86/i8259.c -o $BUILD/i8259.o

# ---------------------------
# Linking kernel
# ---------------------------
echo "Linking kernel"
i686-elf-ld -m elf_i386 -T kernel/linker.ld \
  -o $BUILD/kernel.elf \
  $BUILD/kernel_entry.o \
  $BUILD/kernel.o \
  $BUILD/isr.o \
  $BUILD/irq.o \
  $BUILD/isr_c.o \
  $BUILD/idt.o \
  $BUILD/i8259.o \
  $BUILD/cmos.o \
  $BUILD/rtc.o \
  $BUILD/vga.o \
  $BUILD/keyboard.o \
  $BUILD/mouse.o \
  $BUILD/ps2.o \
  $BUILD/irq_c.o 

echo "Creating kernel binary"
i686-elf-objcopy -O binary $BUILD/kernel.elf $BUILD/kernel.bin

echo "Creating OS image"
cat $BUILD/boot.bin $BUILD/kernel.bin > $BUILD/os.img

echo "Running OS in QEMU"
qemu-system-i386 -drive format=raw,file=$BUILD/os.img
