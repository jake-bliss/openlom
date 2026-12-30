#pragma once
struct __attribute__((aligned(8))) G5Net {
    char p00[0x390];
    char lom_gap_0[16]; int f390;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    void f5047d0(const char *msg) __asm__("__ZN4G10N10nop_5047d0Ei");
};
