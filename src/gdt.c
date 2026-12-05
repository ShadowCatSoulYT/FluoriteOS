#include "gdt.h"

static gdt_entry_t gdt[5];
static struct gdt_ptr gdt_r;
extern void gdt_reload_cs(void);

void gdt_set_entry(int index, uint64_t base, uint32_t limit, uint8_t access, uint8_t flags) {
    gdt[index] = limit & 0xFFFF;
    gdt[index] = gdt[index] | ((base & 0xFFFF) << 16);
    gdt[index] = gdt[index] | ((base & 0xFF0000) << 16);
    gdt[index] = gdt[index] | ((uint64_t)access << 40);
    gdt[index] = gdt[index] | ((uint64_t)(limit & 0xF0000) << 32);
    gdt[index] = gdt[index] | ((uint64_t)(flags & 0xF) << 52);
    gdt[index] = gdt[index] | ((base & 0xFF000000) << 32);
}

void gdt_init() {
    gdt_set_entry(0, 0, 0, 0, 0);
    gdt_set_entry(1, 0, 0, 0x9A, 0xA);
    gdt_set_entry(2, 0, 0, 0x92, 0xC);
    gdt_set_entry(3, 0, 0, 0xFA, 0xA);
    gdt_set_entry(4, 0, 0, 0xF2, 0xC);
    gdt_r.base = (uint64_t)gdt;
    gdt_r.limit = sizeof(gdt) - 1;
    __asm__ volatile ("lgdt %0" : : "m"(gdt_r));
    __asm__ volatile ("mov $0x10, %%ax\n mov %%ax, %%ds\n mov %%ax, %%es\n mov %%ax, %%ss\n" : : : "ax");
    gdt_reload_cs();
    
}
