#pragma once
struct __attribute__((aligned(8))) G7Nw2 {
    char p[0x100];
    char lom_gap_0[16]; int f100;
    char p104[0x390 - 0x104];
    int f390;
    int net_count_active_computers() __asm__("__ZN3G8N26net_count_active_computersEv");
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    int *net_computer_slot_by_id(int i) __asm__("__ZN3G8N23net_computer_slot_by_idEi");
};
