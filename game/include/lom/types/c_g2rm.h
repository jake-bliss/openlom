#pragma once
#include "../lp64.h"

struct __attribute__((aligned(8))) G2rM {
    int f0;
    char lom_gap_0[4]; int f4[2];
    char lom_gap_1[4]; int fc;
    char r[0x4c - 0x10];
    void unit_get_attr_total(int, int *) __asm__("__ZN5G12Sl19unit_get_attr_totalElPi");
    int unit_get_special_effect(int) __asm__("__ZN5G12Sl23unit_get_special_effectEi");
    LOM_VPI f529180() __asm__("__ZN5G12Sl7f529180Ev");
char lom_gap_2[36]; };
static_assert(sizeof(G2rM) == 120, "");
static_assert(__builtin_offsetof(G2rM, fc) == 20, "");
struct __attribute__((aligned(8))) G2rGrp {
    char p[0x4c];
    char lom_gap_0[76]; int unit_count;
    char lom_gap_1[4]; char q[0xc4 - 0x50];
    char lom_gap_2[108]; G2rM fc4[1];
    int army_has_prisoners() __asm__("__ZN5G8Ent18army_has_prisonersEv");
};
