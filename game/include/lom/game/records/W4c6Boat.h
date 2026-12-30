#pragma once
struct __attribute__((aligned(8))) W4c6Boat {
    char p00[0x1c];
    char lom_gap_0[28]; int location;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int real_id;
    char lom_gap_3[4]; char p2c[0x44 - 0x2c];
    char lom_gap_4[24]; int face;
    char lom_gap_5[4]; char p48[4];
    char lom_gap_6[4]; int ncargo;
    char lom_gap_7[4]; char p50[0xc4 - 0x50];
    char lom_gap_8[108]; char slots[1];
    int f4207b0(int mask) __asm__("__ZN5ArmyH25army_masked_movement_maskEj");
    void f420b80(int a, int b, int c, int d, int e, int f) __asm__("__ZN5ArmyW20army_order_long_moveEiiiiii");
    int f420890(int a) __asm__("__ZN4Self14army_tu_420890Ei");
};
