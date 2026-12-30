#pragma once
struct __attribute__((aligned(8))) G5UiMem {
    char c[0x20];
    void surface_clear_fields() __asm__("__ZN4G6Pl20surface_clear_fieldsEv");
    ~G5UiMem() __asm__("__lom_thisret___ZN4G6Pl7f495590Ev");
char lom_gap_0[32]; };
