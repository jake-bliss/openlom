#pragma once
struct G7Ey {
    char p0[0xc];
    char lom_gap_0[12]; int x; char lom_gap_1[4]; int  y;
    char lom_gap_2[4]; char p14[8];
    char lom_gap_3[8]; int loc;
    char lom_gap_4[4]; char p20[0xc];
    char lom_gap_5[12]; G7Cq *q2c;
    unsigned f30;
    char lom_gap_6[4]; char p34[0x10];
    char lom_gap_7[16]; int f44;
    char lom_gap_8[4]; char p48[0x544 - 0x48];
    char lom_gap_9[780]; int f544;
    void f41dc10(int a) __asm__("__ZN4Self14army_tu_41dc10Ei");
    void f41dbd0(int a, int b, int c) __asm__("__ZN4Self14army_tu_41dbd0Eiii");
    void f41efa0(unsigned a) __asm__("__ZN5Ent4114army_set_stateEi");
    void f4193e0(int a) __asm__("__ZN5ArmyH16army_turn_towardEi");
    void f424080() __asm__("__ZN1S1fEv$f068ad9f");
};
