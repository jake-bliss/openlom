#pragma once
struct __attribute__((aligned(8))) G5NetW {
    char p00[0x100];
    char lom_gap_0[16]; int f100;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    int *net_computer_slot_by_id(int i) __asm__("__ZN3G8N23net_computer_slot_by_idEi");
};
