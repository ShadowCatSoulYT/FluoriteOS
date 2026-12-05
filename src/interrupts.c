#include "interrupts.h"
#include "terminal.h"
#include "globaltools.h"

struct IDT_entery idt[256];
struct IDTP idtr;
extern void exception_0(void);
extern void exception_1(void);
extern void exception_6(void);
extern void exception_8(void);
extern void exception_10(void);
extern void exception_11(void);
extern void exception_12(void);
extern void exception_13(void);
extern void exception_14(void);
extern void exception_18(void);
extern void exception_21(void);

void idt_set_gate(int vector, uint64_t handler_address, uint8_t attributes) {

    idt[vector].offset_low = (uint16_t)handler_address;

    idt[vector].offset_middle = (uint16_t)(handler_address >> 16);

    idt[vector].offset_high = (uint32_t)(handler_address >> 32);

    idt[vector].selector = 0x08;

    idt[vector].type_attr = attributes;
    idt[vector].ist = 0;
    idt[vector].zero = 0;

}

void general_handler(registers_t* r, uint64_t cr2) {
    switch (r->vector) {
        case 0:
            panic(0, cr2, r->error_code);
            break;
        case 1:
            nwrite("  [EXP] Debug Exception", 2, true);
            r->rflags &= ~0x100;
            break;
        case 6:
            panic(6, cr2, r->error_code);
            break;
        case 8:
            panic(8, cr2, r->error_code);
            break;
        case 10:
            panic(10, cr2, r->error_code);
            break;
        case 11:
            panic(11, cr2, r->error_code);
            break;
        case 12:
            panic(12, cr2, r->error_code);
            break;
        case 13:
            panic(13, cr2, r->error_code);
            break;
        case 14:
            panic(14, cr2, r->error_code);
            break;
        case 18:
            panic(18, cr2, r->error_code);
            break;
        case 21:
            panic(21, cr2, r->error_code);
            break;
        default:
            panic(999, cr2, r->error_code);
            break;
    }
    hcf();
}

void InitiateIDT(void) {
    idt_set_gate(0, (uint64_t)exception_0, 0x8E);
    idt_set_gate(1, (uint64_t)exception_1, 0x8E);
    idt_set_gate(6, (uint64_t)exception_6, 0x8E);
    idt_set_gate(8, (uint64_t)exception_8, 0x8E);
    idt_set_gate(10, (uint64_t)exception_10, 0x8E);
    idt_set_gate(11, (uint64_t)exception_11, 0x8E);
    idt_set_gate(12, (uint64_t)exception_12, 0x8E);
    idt_set_gate(13, (uint64_t)exception_13, 0x8E);
    idt_set_gate(14, (uint64_t)exception_14, 0x8E);
    idt_set_gate(18, (uint64_t)exception_18, 0x8E);
    idt_set_gate(21, (uint64_t)exception_21, 0x8E);
    
    idtr.limit = sizeof(idt) - 1;
    idtr.base = (uint64_t)&idt;
    __asm__ volatile ("lidt %0" : : "m"(idtr));
    nwrite("[LOAD] IDT loaded", 3, true);

    __asm__ ("int $1");
}

