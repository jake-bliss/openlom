#pragma once
struct __attribute__((aligned(8))) G7Rt {
    char p[0x4c10];
    char lom_gap_0[8]; int w4c10;
    int net_close() __asm__("__ZN4G7Ow9net_closeEv");
    void net_assign_leader(int a, int b) __asm__("__ZN7G7Slots17net_assign_leaderEii");
    void f4b4570();
};
