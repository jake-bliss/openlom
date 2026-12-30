extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern "C" void *memcpy(void *, const void *, unsigned);
#pragma intrinsic(memcpy)
extern int army_memory_bytes;
extern int army_changed_proc, g_5a7bf8;
struct __attribute__((aligned(8))) G1CSlotM {
    int w[19];
    G1CSlotM() __asm__("__lom_thisret___ZN5G12St7f526e40Ev");
    ~G1CSlotM() __asm__("__lom_thisret___ZN5G12St7f526e90Ev");
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
char lom_gap_0[44]; };
struct G1CArmyCp : Holder6 {
    char p30[0x48 - 0x30];
    char lom_gap_0[24]; int f48;
    char lom_gap_1[4]; int unit_count;
    char lom_gap_2[4]; char p50[0xc0 - 0x50];
    char lom_gap_3[104]; char c0;
    char pc1[3];
    G1CSlotM slots[15];
    char p538[0x55c - 0x538];
    MemA a;
    MemB b;
    char p58c[0x5dc - 0x58c];
    G1CArmyCp(G1CArmyCp *src) : c0(0)
    {
        army_memory_bytes += 0x5dc;
        f419d00(src);
    }
    ~G1CArmyCp() __asm__("__ZN5ArmyCD1Ev");
    void f419d00(G1CArmyCp *src) __asm__("__ZN6ArmyCp18army_copy_snapshotEPKS_");
    void f4117f0(int z) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
    int army_swap_commander_groups(int a, int b);
 virtual void scalar_dtor_slot(unsigned lom_fl) override { this->~G1CArmyCp(); if (lom_fl & 1) lom_free_this(this); } char lom_gap_4[16]; };
int G1CArmyCp::army_swap_commander_groups(int a, int b)
{
    if (a < 0 || a >= unit_count || slots[a].f525fc0() < 0)
        return 0;
    if (b < 0 || b >= unit_count || slots[b].f525fc0() < 0)
        return 0;
    if (b == a)
        return 0;
    if (b < a) {
        int t = a;
        a = b;
        b = t;
    }
    G1CArmyCp tmp(this);
    int n1 = 0;
    int i;
    for (i = a; i < unit_count; i++) {
        if (i > a && tmp.slots[i].f525fc0() >= 0)
            break;
        n1++;
    }
    int n2 = 0;
    for (i = b; i < unit_count; i++) {
        if (i > b && tmp.slots[i].f525fc0() >= 0)
            break;
        n2++;
    }
    if (n1 == n2) {
        for (i = 0; i < n1; i++) {
            *(Slot4c *)&slots[a + i] = *(Slot4c *)&tmp.slots[b + i];
            *(Slot4c *)&slots[b + i] = *(Slot4c *)&tmp.slots[a + i];
        }
    } else {
#ifdef __LP64__
        if (n2 > 0)
            lom_urow_copy(&slots[a], &tmp.slots[b], n2);
        int mid = b - a - n1;
        if (mid > 0)
            lom_urow_copy(&slots[a + n2], &tmp.slots[a + n1], mid);
        if (n1 > 0)
            lom_urow_copy(&slots[b + n2 - n1], &tmp.slots[a], n1);
#else
        if (n2 > 0)
            memcpy(&slots[a], &tmp.slots[b], (n2 * 0x4c) & ~3);
        int mid = b - a - n1;
        if (mid > 0)
            memcpy(&slots[a + n2], &tmp.slots[a + n1], (mid * 0x4c) & ~3);
        if (n1 > 0)
            memcpy(&slots[b + n2 - n1], &tmp.slots[a], (n1 * 0x4c) & ~3);
#endif
    }
    tmp.f4117f0(0);
    vslot11();
    if (f48 == g_rec_5a7d90[local_player_record_index].first && (PF(this, unsigned char, 96) & 0x20) != 0)
        g_vm_5a7b78->exec_checked(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    return 1;
}
