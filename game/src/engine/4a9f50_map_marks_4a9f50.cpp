#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/loccell.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
extern char combat_attacker_army[];
extern char g_5aa7d8[];
extern char g_5aa850[];
extern char combat_defender_army[];
extern char g_5aadb4[];
extern char g_5aae2c[];
extern char g_5ae8e8[];
int __stdcall g7_4a9ea0(int a, int b);
int __stdcall g7_4a9e00(int id);
struct E2K1 {
    int f4154a0() __asm__("__ZN5ArmyH16army_count_boatsEv");
};
struct E2K2 {
    unsigned f521e30() __asm__("__ZN5G11Id16unit_type_is_airEv");
    unsigned f521e50() __asm__("__ZN5G11Id10bit_521e50Ev");
    unsigned f521e70() __asm__("__ZN5G11Id10bit_521e70Ev");
};
struct E2K3 {
    int f4551a0(int a) __asm__("__ZN5G2rSl26city_battle_wall_directionEi");
};
struct E2Mk : Map {
    void map_marks();
};
#define E2GCL (*(char *)&g_583100)
#define E2F6A4 (*(int *)&g_5aa7d0)
#define E2F6A8 (*(int *)&combat_attacker_player)
#define E2F6AC (*(int *)&g_5aa7d8)
#define E2C3C (*(int *)&combat_defender_player)
#define E2C4C (*(int *)&g_5aadb4)
void E2Mk::map_marks()
{
    int u5 = *(int *)&g_5af144;
    int iVar11 = 0;
    int bVar1 = 0;
    int bVar2 = 0;
    int bVar3, bVar4;
    unsigned local_18, uVar6;
    int iVar7, iVar8, iVar9, iVar14;
    unsigned *puVar10;
    unsigned char *pbVar12;
    int *piVar13;
    if (0 < loc_count) {
#ifndef __LP64__
        puVar10 = locs + 1;
#endif
        bVar1 = 0;
        do {
#ifdef __LP64__
            puVar10 = &LOM_LOCFL(locs, iVar11);
#endif
            if ((*puVar10 & 0x400) != 0)
                bVar1 = 1;
            if ((*puVar10 & 0x800) != 0)
                bVar2 = 1;
            if (bVar1 && bVar2)
                return;
            iVar11 = iVar11 + 1;
#ifndef __LP64__
            puVar10 = puVar10 + 2;
#endif
        } while (iVar11 < loc_count);
    }
    iVar11 = ((E2K1 *)&combat_attacker_army)->f4154a0();
    if (iVar11 == 0) {
        iVar11 = ((E2K1 *)&combat_defender_army)->f4154a0();
        local_18 = 0x40000;
        if (iVar11 != 0)
            goto LAB_4a9fd1;
    } else {
    LAB_4a9fd1:
        local_18 = 0x80000;
    }
    if (E2GCL != 1)
        goto LAB_4aa8f3;
    bVar3 = 0;
    bVar4 = 0;
    iVar11 = ((E2K1 *)&combat_attacker_army)->f4154a0();
    iVar14 = 0;
    if (0 < E2F6AC) {
#ifdef __LP64__
        pbVar12 = (unsigned char *)lom_urow(&combat_attacker_army, 0);
#else
        pbVar12 = (unsigned char *)&g_5aa850;
#endif
        bVar3 = 0;
        do {
            ((E2K2 *)pbVar12)->f521e30();
            uVar6 = ((E2K2 *)pbVar12)->f521e50();
            if (uVar6 != 0)
                bVar4 = 1;
            uVar6 = ((E2K2 *)pbVar12)->f521e70();
            if (uVar6 != 0)
                bVar3 = 1;
            iVar14 = iVar14 + 1;
#ifdef __LP64__
            pbVar12 = (unsigned char *)lom_slot4c_nextp((char *)pbVar12);
#else
            pbVar12 = pbVar12 + 0x4c;
#endif
        } while (iVar14 < E2F6AC);
    }
    if (iVar11 != 0 || (bVar3 && !bVar4)) {
        local_18 = 0x80000;
        iVar11 = g7_4a9ea0(E2F6A8, 0x80000);
        if (E2F6A4 == 0 || E2F6A4 == 4) {
            uVar6 = 0x80000;
            iVar14 = lh / 2;
        LAB_4aa449:
            iVar8 = iVar14 + 3;
            iVar14 = iVar14 - 3;
            iVar9 = lw / 2 - u5;
            iVar7 = 0;
        } else if (E2F6A4 == 1 || E2F6A4 == 5) {
            uVar6 = 0x80000;
            iVar14 = lh / 2 - u5;
            iVar8 = iVar14 + 3;
            iVar7 = lw / 2 - u5;
            iVar9 = iVar7 + 3;
        } else if (E2F6A4 == 2 || E2F6A4 == 6) {
            iVar11 = -1;
            uVar6 = 0x80000;
            iVar7 = lw / 2;
            iVar8 = lh / 2 - u5;
            iVar9 = iVar7 + 3;
            iVar14 = 0;
            iVar7 = iVar7 - 3;
        } else {
            if (E2F6A4 != 3 && E2F6A4 != 7)
                goto LAB_4aa46c;
            uVar6 = 0x80000;
            iVar8 = lh / 2 + u5;
            iVar7 = lw / 2 - u5;
            iVar14 = iVar8 - 3;
            iVar9 = iVar7 + 3;
        }
    LAB_4aa465:
        map_mark_retreat_rect(E2F6A8, iVar7, iVar9, iVar14, iVar8, uVar6, iVar11);
    } else {
        if (!bVar3) {
            if (!bVar4) {
                local_18 = 0x100000;
                if (E2F6A4 != 0 && E2F6A4 != 4) {
                    if (E2F6A4 == 1 || E2F6A4 == 5) {
                        iVar11 = -1;
                        uVar6 = 0x100000;
                        iVar14 = lh / 2 - u5;
                        iVar8 = iVar14 + 3;
                        iVar7 = lw / 2 - u5;
                        iVar9 = iVar7 + 3;
                    } else if (E2F6A4 == 2 || E2F6A4 == 6) {
                        iVar11 = -1;
                        uVar6 = 0x100000;
                        iVar7 = lw / 2;
                        iVar8 = lh / 2 - u5;
                        iVar9 = iVar7 + 3;
                        iVar14 = 0;
                        iVar7 = iVar7 - 3;
                    } else {
                        if (E2F6A4 != 3 && E2F6A4 != 7)
                            goto LAB_4aa46c;
                        iVar11 = -1;
                        uVar6 = 0x100000;
                        iVar8 = lh / 2 + u5;
                        iVar7 = lw / 2 - u5;
                        iVar14 = iVar8 - 3;
                        iVar9 = iVar7 + 3;
                    }
                    goto LAB_4aa465;
                }
                iVar11 = -1;
                uVar6 = 0x100000;
                iVar14 = lh / 2;
                goto LAB_4aa449;
            }
            if (!bVar4)
                goto LAB_4aa16f;
        LAB_4aa27c:
            local_18 = 0x40000;
            iVar11 = g7_4a9ea0(E2F6A8, 0x40000);
            if (E2F6A4 == 0 || E2F6A4 == 4) {
                uVar6 = 0x40000;
                iVar14 = lh / 2;
                goto LAB_4aa449;
            }
            if (E2F6A4 == 1 || E2F6A4 == 5) {
                uVar6 = 0x40000;
                iVar14 = lh / 2 - u5;
                iVar8 = iVar14 + 3;
                iVar7 = lw / 2 - u5;
                iVar9 = iVar7 + 3;
            } else if (E2F6A4 == 2 || E2F6A4 == 6) {
                uVar6 = 0x40000;
                iVar7 = lw / 2;
                iVar8 = lh / 2 - u5;
                iVar9 = iVar7 + 3;
                iVar14 = 0;
                iVar7 = iVar7 - 3;
            } else {
                if (E2F6A4 != 3 && E2F6A4 != 7)
                    goto LAB_4aa46c;
                uVar6 = 0x40000;
                iVar8 = lh / 2 + u5;
                iVar7 = lw / 2 - u5;
                iVar14 = iVar8 - 3;
                iVar9 = iVar7 + 3;
            }
            goto LAB_4aa465;
        }
    LAB_4aa16f:
        if (bVar3 && bVar4) {
            iVar11 = g7_4a9ea0(E2F6A8, 0x80000);
            if (E2F6A4 == 0 || E2F6A4 == 4) {
                iVar7 = lh / 2;
                iVar9 = iVar7 + 3;
                iVar7 = iVar7 - 3;
                iVar14 = lw / 2 - u5;
                iVar8 = 0;
            } else if (E2F6A4 == 1 || E2F6A4 == 5) {
                iVar7 = lh / 2 - u5;
                iVar9 = iVar7 + 3;
                iVar8 = lw / 2 - u5;
                iVar14 = iVar8 + 3;
            } else if (E2F6A4 == 2 || E2F6A4 == 6) {
                iVar8 = lw / 2;
                iVar9 = lh / 2 - u5;
                iVar14 = iVar8 + 3;
                iVar7 = 0;
                iVar8 = iVar8 - 3;
            } else {
                if (E2F6A4 != 3 && E2F6A4 != 7)
                    goto LAB_4aa27c;
                iVar9 = lh / 2 + u5;
                iVar8 = lw / 2 - u5;
                iVar7 = iVar9 - 3;
                iVar14 = iVar8 + 3;
            }
            map_mark_retreat_rect(E2F6A8, iVar8, iVar14, iVar7, iVar9, 0x80000, iVar11);
            goto LAB_4aa27c;
        }
    }
LAB_4aa46c:
    bVar4 = 0;
    bVar3 = 0;
    iVar11 = ((E2K1 *)&combat_defender_army)->f4154a0();
    iVar14 = 0;
    if (0 < E2C4C) {
#ifdef __LP64__
        piVar13 = (int *)lom_urow(&combat_defender_army, 0);
#else
        piVar13 = (int *)&g_5aae2c;
#endif
        do {
            ((E2K2 *)piVar13)->f521e30();
            uVar6 = ((E2K2 *)piVar13)->f521e50();
            if (uVar6 != 0)
                bVar4 = 1;
            uVar6 = ((E2K2 *)piVar13)->f521e70();
            if (uVar6 != 0)
                bVar3 = 1;
            iVar14 = iVar14 + 1;
#ifdef __LP64__
            piVar13 = (int *)lom_slot4c_nextp((char *)piVar13);
#else
            piVar13 = piVar13 + 0x13;
#endif
        } while (iVar14 < E2C4C);
    }
    if (iVar11 != 0 || (bVar3 && !bVar4)) {
        local_18 = 0x80000;
        iVar11 = g7_4a9ea0(E2C3C, 0x80000);
        if (E2F6A4 == 0 || E2F6A4 == 4) {
            uVar6 = 0x80000;
            iVar14 = lh / 2;
            goto LAB_4aa8d0;
        }
        if (E2F6A4 == 1 || E2F6A4 == 5) {
            uVar6 = 0x80000;
            iVar14 = lh / 2 - u5;
            iVar8 = iVar14 + 3;
            iVar7 = lw / 2 - u5;
            iVar9 = iVar7 + 3;
        } else if (E2F6A4 == 2 || E2F6A4 == 6) {
            uVar6 = 0x80000;
            iVar7 = lw / 2;
            iVar8 = lh / 2 - u5;
            iVar9 = iVar7 + 3;
            iVar14 = 0;
            iVar7 = iVar7 - 3;
        } else {
            if (E2F6A4 != 3 && E2F6A4 != 7)
                goto LAB_4aa8f3;
            uVar6 = 0x80000;
            iVar8 = lh / 2 + u5;
            iVar7 = lw / 2 - u5;
            iVar14 = iVar8 - 3;
            iVar9 = iVar7 + 3;
        }
    } else {
        if (bVar3) {
            if (!bVar4)
                goto LAB_4aa8f3;
            iVar11 = g7_4a9ea0(E2C3C, 0x80000);
            if (E2F6A4 == 0 || E2F6A4 == 4) {
                iVar11 = -1;
                iVar7 = lh / 2;
                iVar9 = iVar7 + 3;
                iVar7 = iVar7 - 3;
                iVar14 = lw / 2 - u5;
                iVar8 = 0;
            } else if (E2F6A4 == 1 || E2F6A4 == 5) {
                iVar7 = lh / 2 - u5;
                iVar9 = iVar7 + 3;
                iVar8 = lw / 2 - u5;
                iVar14 = iVar8 + 3;
            } else if (E2F6A4 == 2 || E2F6A4 == 6) {
                iVar11 = -1;
                iVar8 = lw / 2;
                iVar9 = lh / 2 - u5;
                iVar14 = iVar8 + 3;
                iVar7 = 0;
                iVar8 = iVar8 - 3;
            } else {
                if (E2F6A4 != 3 && E2F6A4 != 7)
                    goto LAB_4aa702;
                iVar9 = lh / 2 + u5;
                iVar8 = lw / 2 - u5;
                iVar7 = iVar9 - 3;
                iVar14 = iVar8 + 3;
            }
            map_mark_retreat_rect(E2C3C, iVar8, iVar14, iVar7, iVar9, 0x80000, iVar11);
        } else if (!bVar4) {
            local_18 = 0x100000;
            if (E2F6A4 == 0 || E2F6A4 == 4) {
                iVar11 = -1;
                uVar6 = 0x100000;
                iVar14 = lh / 2;
                goto LAB_4aa8d0;
            }
            if (E2F6A4 == 1 || E2F6A4 == 5) {
                iVar11 = -1;
                uVar6 = 0x100000;
                iVar14 = lh / 2 - u5;
                iVar8 = iVar14 + 3;
                iVar7 = lw / 2 - u5;
                iVar9 = iVar7 + 3;
            } else if (E2F6A4 == 2 || E2F6A4 == 6) {
                iVar11 = -1;
                uVar6 = 0x100000;
                iVar7 = lw / 2;
                iVar8 = lh / 2 - u5;
                iVar9 = iVar7 + 3;
                iVar14 = 0;
                iVar7 = iVar7 - 3;
            } else {
                if (E2F6A4 != 3 && E2F6A4 != 7)
                    goto LAB_4aa8f3;
                iVar11 = -1;
                uVar6 = 0x100000;
                iVar8 = lh / 2 + u5;
                iVar7 = lw / 2 - u5;
                iVar14 = iVar8 - 3;
                iVar9 = iVar7 + 3;
            }
            goto LAB_4aa8ec;
        }
    LAB_4aa702:
        local_18 = 0x40000;
        iVar11 = g7_4a9ea0(E2C3C, 0x40000);
        if (E2F6A4 == 0 || E2F6A4 == 4) {
            iVar11 = -1;
            uVar6 = 0x40000;
            iVar14 = lh / 2;
        LAB_4aa8d0:
            iVar8 = iVar14 + 3;
            iVar14 = iVar14 - 3;
            iVar9 = lw / 2 - u5;
            iVar7 = 0;
        } else if (E2F6A4 == 1 || E2F6A4 == 5) {
            uVar6 = 0x40000;
            iVar14 = lh / 2 - u5;
            iVar8 = iVar14 + 3;
            iVar7 = lw / 2 - u5;
            iVar9 = iVar7 + 3;
        } else if (E2F6A4 == 2 || E2F6A4 == 6) {
            iVar11 = -1;
            uVar6 = 0x40000;
            iVar7 = lw / 2;
            iVar8 = lh / 2 - u5;
            iVar9 = iVar7 + 3;
            iVar14 = 0;
            iVar7 = iVar7 - 3;
        } else {
            if (E2F6A4 != 3 && E2F6A4 != 7)
                goto LAB_4aa8f3;
            uVar6 = 0x40000;
            iVar8 = lh / 2 + u5;
            iVar7 = lw / 2 - u5;
            iVar14 = iVar8 - 3;
            iVar9 = iVar7 + 3;
        }
    }
LAB_4aa8ec:
    map_mark_retreat_rect(E2C3C, iVar7, iVar9, iVar14, iVar8, uVar6, iVar11);
LAB_4aa8f3:
    if (E2GCL == 2) {
        iVar11 = ((E2K3 *)&g_5ae8e8)->f4551a0(0);
        if (iVar11 == 0 || iVar11 == 7) {
            map_mark_retreat_rect(E2C3C, 0x2a, 0x2f, 0x14, 0x1c, local_18, -1);
            map_mark_retreat_rect(E2F6A8, 0, 6, 0x14, 0x1c, local_18, -1);
        } else if (iVar11 == 1 || iVar11 == 2) {
            map_mark_retreat_rect(E2C3C, 0x14, 0x1c, 0x2a, 0x2f, local_18, -1);
            map_mark_retreat_rect(E2F6A8, 0x14, 0x1c, 0, 6, local_18, -1);
        } else if (iVar11 == 3 || iVar11 == 4) {
            map_mark_retreat_rect(E2C3C, 0, 6, 0x14, 0x1c, local_18, -1);
            map_mark_retreat_rect(E2F6A8, 0x2a, 0x2f, 0x14, 0x1c, local_18, -1);
        } else {
            map_mark_retreat_rect(E2C3C, 0x14, 0x1c, 0, 6, local_18, -1);
            map_mark_retreat_rect(E2F6A8, 0x14, 0x1c, 0x2a, 0x2f, local_18, -1);
        }
    }
    if (E2GCL == 3) {
        if (bVar1 && !bVar2) {
            map_or_loc_flags_if_masked(0x400, 0x800);
            return;
        }
        if (!bVar1 && bVar2) {
            map_or_loc_flags_if_masked(0x800, 0x400);
            return;
        }
        iVar11 = g7_4a9e00(E2C3C);
        if (iVar11 == -1)
            iVar11 = g7_4a9e00(E2F6A8);
        if (-1 < iVar11 && iVar11 < 8) {
            if (iVar11 == 0 || iVar11 == 4) {
                iVar11 = lh / 2;
                map_mark_retreat_rect(E2F6A8, 0, lw / 2 - u5, iVar11 - 3, iVar11 + 3, local_18, -1);
                iVar11 = lh / 2;
                map_mark_retreat_rect(E2C3C, 0, lw / 2 - u5, iVar11 - 3, iVar11 + 3, local_18, -1);
                return;
            }
            if (iVar11 == 1 || iVar11 == 5) {
                iVar14 = lh / 2 - u5;
                iVar11 = lw / 2 - u5;
                map_mark_retreat_rect(E2F6A8, iVar11, iVar11 + 3, iVar14, iVar14 + 3, local_18, -1);
                iVar14 = lh / 2 - u5;
                iVar11 = lw / 2 - u5;
                map_mark_retreat_rect(E2C3C, iVar11, iVar11 + 3, iVar14, iVar14 + 3, local_18, -1);
                return;
            }
            if (iVar11 == 2 || iVar11 == 6) {
                iVar11 = lw / 2;
                map_mark_retreat_rect(E2F6A8, iVar11 - 3, iVar11 + 3, 0, lh / 2 - u5, local_18, -1);
                iVar11 = lw / 2;
                map_mark_retreat_rect(E2C3C, iVar11 - 3, iVar11 + 3, 0, lh / 2 - u5, local_18, -1);
                return;
            }
            if (iVar11 == 3 || iVar11 == 7) {
                iVar11 = lh / 2 + u5;
                iVar14 = lw / 2 - u5;
                map_mark_retreat_rect(E2F6A8, iVar14, iVar14 + 3, iVar11 - 3, iVar11, local_18, -1);
                iVar11 = lh / 2 + u5;
                iVar14 = lw / 2 - u5;
                map_mark_retreat_rect(E2C3C, iVar14, iVar14 + 3, iVar11 - 3, iVar11, local_18, -1);
                return;
            }
        }
    }
}
