#pragma once
struct __attribute__((aligned(8))) G8Pl {
    char p[0x1d84];
    void fx_set_init(int a, int b, int c) __asm__("__ZN6G1DImp11fx_set_initEiii");
    void fx_set_set_action(int a) __asm__("__ZN6G1DImp17fx_set_set_actionEj");
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
char lom_gap_0[828]; };
