#pragma once
struct __attribute__((aligned(8))) G7UiM {
    char c[0x20];                 
    G7UiM() { surface_memory_bytes += 0x20; surface_clear_fields(); }
    ~G7UiM() { surface_memory_bytes -= 0x20; surface_free(); }
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
char lom_gap_0[32]; };
