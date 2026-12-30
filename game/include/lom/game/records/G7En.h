#pragma once
struct __attribute__((aligned(8))) G7En {
    char p0[4];
    char lom_gap_0[4]; int f4;
    char lom_gap_1[4]; char p8[0x14];
    char lom_gap_2[20]; int f1c;
    char lom_gap_3[4]; char p20[0x10];
    char lom_gap_4[16]; unsigned f30;
    char lom_gap_5[4]; char p34[0x10];
    char lom_gap_6[16]; int f44;
    char lom_gap_7[4]; int f48;
    char lom_gap_8[4]; char p4c[0x78];
    unsigned f407d70() __asm__("__ZN4G1BT22army_flag_bit28_407d70Ev");
    unsigned f407d60() __asm__("__ZN4G1BT17army_is_retreatedEv");
    unsigned f407d80() __asm__("__ZN4G1BT22army_flag_bit11_407d80Ev");
    int f4208d0(int a, int i) __asm__("__ZN4Self14army_tu_4208d0Eii");
char lom_gap_9[112]; };
