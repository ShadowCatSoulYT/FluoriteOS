global gdt_reload_cs
section .text

gdt_reload_cs:
    lea rax, [rel .reload]
    push 0x08
    push rax
    retfq

.reload:
    ret
