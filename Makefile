AsmCompile = nasm
CCompile = gcc
Linker = ld
ARM64_CCompile = clang
ARM64_Linker = ld.lld
ISO = Fluorite.iso
ISOPackage = xorriso
OVMF_CODE = ovmf/OVMF.fd
VNC_PORT ?= 5900
VNC_DISPLAY = $(shell echo $$(($(VNC_PORT) - 5900)))

CFLAGS = -Wall -Wextra -std=gnu11 \
		 -ffreestanding \
		 -fno-stack-protector \
		 -fno-stack-check \
		 -fno-pic -fno-pie \
		 -mno-red-zone \
		 -mno-80387 -mno-mmx -mno-sse -mno-sse2 \
		 -mcmodel=kernel \
		 -march=x86-64 \
		 -Isrc_x64 \
		 -Wno-incompatible-pointer-types \
		 -Ithird_party/flanterm/src

LDFLAGS = -T linker.lds -nostdlib -z max-page-size=0x1000

all: $(ISO)

gdt.o: src_x64/gdt.c
	$(CCompile) $(CFLAGS) -c src_x64/gdt.c -o gdt.o

interrupts.o: src_x64/interrupts.c
	$(CCompile) $(CFLAGS) -c src_x64/interrupts.c -o interrupts.o

Crystalline.o: src_x64/kernel.c
	$(CCompile) $(CFLAGS) -c src_x64/kernel.c -o kernel.o

interrupts_asm.o: src_x64/interrupts.s
	$(AsmCompile) src_x64/interrupts.s -f elf64 -o interrupts_asm.o
gdt_asm.o: src_x64/gdt.s
	$(AsmCompile) src_x64/gdt.s -f elf64 -o gdt_asm.o

flanterm.o: third_party/flanterm/src/flanterm.c
	$(CCompile) $(CFLAGS) -c third_party/flanterm/src/flanterm.c -o flanterm.o

fb.o: third_party/flanterm/src/flanterm_backends/fb.c
	$(CCompile) $(CFLAGS) -c third_party/flanterm/src/flanterm_backends/fb.c -o fb.o

Crystalline.bin: gdt.o interrupts.o Crystalline.o interrupts_asm.o fb.o flanterm.o gdt_asm.o
	$(Linker) $(LDFLAGS) gdt.o interrupts.o kernel.o interrupts_asm.o fb.o flanterm.o gdt_asm.o -o Crystalline.bin

$(ISO): Crystalline.bin limine.conf cd-uefi.bin
	mkdir -p iso_root/boot
	cp Crystalline.bin iso_root/boot
	cp limine.conf iso_root/boot
	cp limine.conf iso_root
	cp cd-uefi.bin iso_root/
	$(ISOPackage) -as mkisofs -R -r -J --efi-boot cd-uefi.bin -efi-boot-part --efi-boot-image -o $(ISO) iso_root

#ignore this
run: $(ISO)
	./run-vnc-workflow.sh

import-github:
	./scripts/import-to-github.sh

start: clean
	$(MAKE) Fluorite.iso
	./run-vnc-workflow.sh
#ignore this

clean:
	rm -rf *.o kernel.bin $(ISO) iso_root

.PHONY: all run arm64 run-arm64 import-github clean start
