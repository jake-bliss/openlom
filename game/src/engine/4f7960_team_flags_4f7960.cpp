#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) D4Tm {
    char p0[0x48];
    char lom_gap_0[72]; int f48;
    char lom_gap_1[4]; int f4c;
    int f4154a0() __asm__("__ZN5ArmyH16army_count_boatsEv");
    void army_layout_unit_groups() __asm__("__ZN4G9Pg23army_layout_unit_groupsEv");
    signed char f4e72b0(int i) __asm__("__lom_abi_2c87786065");
};
extern D4Tm combat_attacker_army;
extern D4Tm combat_defender_army;
extern EntityTable map_entity_table;
extern int map_entity_high_index;
extern int g_5ae998;
void team_flags_4f7960()
{
    int i;
    char B[15], A[15];
    signed char T1[16], T2[16];
    int hi = map_entity_high_index;
    int lo = g_5ae998;
    int n1 = combat_attacker_army.f4154a0();
    int n2 = combat_defender_army.f4154a0();
    if (n1 <= 0 && n2 <= 0) return;
    combat_attacker_army.army_layout_unit_groups();
    for (i = 0; i < combat_attacker_army.f4c; i++) T1[i] = combat_attacker_army.f4e72b0(i);
    combat_defender_army.army_layout_unit_groups();
    for (i = 0; i < combat_defender_army.f4c; i++) T2[i] = combat_defender_army.f4e72b0(i);
    {
        memset(B, 1, 15);
        memset(A, 1, 15);
        for (i = lo; i <= hi; i++) {
            ArmyUnit *e = map_entity_table.get_army(i);
            if (e && e->class_id == 0 && e->sub.f415470()) {
                if (e->owner == combat_attacker_army.f48) {
                    if (e->flags & 0x100) A[e->f5ac_s] = 0;
                } else if (e->owner == combat_defender_army.f48) {
                    if (e->flags & 0x100) B[e->f5ac_s] = 0;
                }
            }
        }
        for (i = lo; i <= hi; i++) {
            ArmyUnit *e = map_entity_table.get_army(i);
            if (e && e->class_id == 0 && (e->flags & 0x10000000)) {
                if (e->owner == combat_attacker_army.f48) {
                    int t = T1[e->f5ac_s];
                    if (t > 0 && A[t] == 0) e->flags |= 0x100;
                } else if (e->owner == combat_defender_army.f48) {
                    int t = T2[e->f5ac_s];
                    if (t > 0 && B[t] == 0) e->flags |= 0x100;
                }
            }
        }
    }
    {
        memset(B, 1, 15);
        memset(A, 1, 15);
        for (i = lo; i <= hi; i++) {
            ArmyUnit *e = map_entity_table.get_army(i);
            if (e && e->class_id == 0 && e->sub.f415470()) {
                if (e->owner == combat_attacker_army.f48) {
                    if (e->flags & 0x400) A[e->f5ac_s] = 0;
                } else if (e->owner == combat_defender_army.f48) {
                    if (e->flags & 0x400) B[e->f5ac_s] = 0;
                }
            }
        }
        for (i = lo; i <= hi; i++) {
            ArmyUnit *e = map_entity_table.get_army(i);
            if (e && e->class_id == 0 && (e->flags & 0x10000000)) {
                if (e->owner == combat_attacker_army.f48) {
                    int t = T1[e->f5ac_s];
                    if (t > 0 && A[t] == 0) e->flags |= 0x400;
                } else if (e->owner == combat_defender_army.f48) {
                    int t = T2[e->f5ac_s];
                    if (t > 0 && B[t] == 0) e->flags |= 0x400;
                }
            }
        }
    }
}
