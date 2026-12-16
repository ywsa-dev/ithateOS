.PHONY: all clean

all: os.bin

boot.bin: boot.asm
	@echo boot.asm build....
	@nasm -f bin boot.asm -o boot.bin

entry.o: entry.asm
	@echo entry.asm build....
	@nasm -f elf32 entry.asm -o entry.o

kernel.o: kernel.c
	@echo kernel.c build....
	@gcc -m32 -ffreestanding -fno-pie -O2 -c kernel.c -o kernel.o

kernel.bin: entry.o kernel.o linker.ld
	@echo linker build....
	@ld -m elf_i386 -T linker.ld -o kernel.bin entry.o kernel.o --oformat binary

os.bin: boot.bin kernel.bin
	@echo copy....
	@cat boot.bin kernel.bin > os.bin
	@truncate -s 64K os.bin

clean:
	@rm -f boot.bin entry.o kernel.o kernel.bin kernel.bin