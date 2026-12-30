#pragma once

#include "eng_unit.h"
#include "army_head.h"

struct Entity;
struct Map;
struct Entity;
struct Map;
struct ArmyA : ArmyHead {
#include "army_calls.h"
};

struct ArmyC : Holder6 {
    char p30[0x48 - 0x30];
    char lom_gap_0[24]; int f48;
    char lom_gap_1[4]; int unit_count;
    char lom_gap_2[4]; char p50[0xc0 - 0x50];
    char lom_gap_3[104]; char c0;
    char pc1[3];
    SlotM6 slots[15];
    char p538[0x55c - 0x538];
    MemA a;
    MemB b;
    Obj6 *p58c;
    char p590[0x598 - 0x590];
    Obj6 *p598;
    char p59c[0x5dc - 0x59c];
    ArmyC();
    ArmyC(int owner);
    int read(void *fp);
    ~ArmyC(); virtual void scalar_dtor_slot(unsigned);
    void init();
char lom_gap_4[8]; 
#include "army_calls.h"
};

#ifdef __LP64__
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Winvalid-offsetof"
static_assert(sizeof(Slot4c) == 120 && sizeof(SlotM6) == 120, "");
static_assert(sizeof(ArmyA) == 2184 && sizeof(ArmyC) == 2416 && sizeof(EngUnit) == 2400, "");
static_assert(__builtin_offsetof(ArmyA, slots) == 384 && __builtin_offsetof(ArmyC, slots) == 384, "");
static_assert(__builtin_offsetof(ArmyA, unit_count) == __builtin_offsetof(ArmyC, unit_count), "");
static_assert(__builtin_offsetof(EngUnit, real_id) == 80 && __builtin_offsetof(EngUnit, flags) == 96, "");
static_assert(__builtin_offsetof(EngUnit, flags2) == 384 + 64, "");
static_assert(__builtin_offsetof(EngUnit, v538) == sizeof(ArmyA), "");
static_assert(__builtin_offsetof(EngUnit, orig_owner) == 2380 && __builtin_offsetof(EngUnit, tortured) == 2396, "");
#pragma clang diagnostic pop
#endif
