#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/items/artifacts.h"
#include "../../include/lom/lp64.h"
extern "C" void *memcpy(void *, const void *, unsigned) __asm__("_lom_crt_memcpy");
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
    int f422fa0(int a, int b);
    int army_move_into_group_423320(int a, int b);
 virtual void scalar_dtor_slot(unsigned lom_fl) override { this->~G1CArmyCp(); if (lom_fl & 1) lom_free_this(this); } char lom_gap_4[16]; };
int G1CArmyCp::army_move_into_group_423320(int a, int b)
{
    if (a < 0 || a >= unit_count || b < 0 || b >= unit_count)
        return 0;
    if (slots[a].f525fc0() >= 0 || slots[b].f525fc0() < 0)
        return 0;
    int i;
    for (i = a; i >= 0; i--)
        if (slots[i].f525fc0() >= 0)
            break;
    if (i == b)
        return 1;
    int j = unit_count - 1;
    if (b != j) {
        for (j = b + 1; j < unit_count; j++)
            if (slots[j].f525fc0() >= 0)
                break;
        j--;
    }
    if (a == j)
        return 1;
    G1CArmyCp tmp(this);
    if (a < j) {
        memcpy(&slots[a], &tmp.slots[a + 1], (j * sizeof(G1CSlotM) - a * sizeof(G1CSlotM)) & ~3);
    } else {
        j++;
        for (i = a; i >= j + 1; i--)
            *(Slot4c *)&slots[i] = *(Slot4c *)&tmp.slots[i - 1];
    }
    *(Slot4c *)&slots[j] = *(Slot4c *)&tmp.slots[a];
    tmp.f4117f0(0);
    vslot11();
    if (f48 == g_rec_5a7d90[local_player_record_index].first && (PF(this, unsigned char, 96) & 0x20) != 0)
        g_vm_5a7b78->exec_checked(army_changed_proc, LOM_GPAY(g_5a7bf8), 0);
    return 1;
}
