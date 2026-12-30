#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/army_unit.h"
struct E3Us {
    void script_raise_error_message(char *) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
};
struct E3Tb {
    ArmyUnit *f4f6000(int) __asm__("__ZN11EntityTable3getEi");
};
struct E3Fm {
    void army_layout_unit_groups() __asm__("__ZN4G9Pg23army_layout_unit_groupsEv");
    int army_unit_index_to_group_position(int, int *, int *, int) __asm__("__ZN4G9Pg33army_unit_index_to_group_positionEiPiS0_i");
};
extern E3Tb map_entity_table;
extern E3Fm combat_attacker_army, combat_defender_army;
extern int combat_attacker_player, combat_defender_player, combat_attacker_army_id;
extern E3Us *game_script_vm;
int f45a100(int, int, int, int) __asm__("__Z18loc_offset_rotatediiii");
struct __attribute__((aligned(8))) E3Cb : Map {
    int f4a8b50(int, int) __asm__("__ZN3Map9directionEii");
    void f4a6dd0(ArmyUnit *, int, int) __asm__("__ZN3Map11move_entityEP6Entityii");
    int f4a6f60(int, unsigned) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
    void f468320(int, int, int, int, int, int, int) __asm__("__ZN7G3KGrid21map_mark_retreat_rectEiiiiiji");
    void f4a9f50() __asm__("__ZN4E2Mk9map_marksEv");
    void f4aac90() __asm__("__ZN4G7Mc7f4aac90Ev");
    void f4a6470() __asm__("__ZN3Map14clear_entitiesEv");
    void sprite_zorder_draw_all(int) __asm__("__ZN5G7ZSl22sprite_zorder_draw_allEi");
    void combat_place_armies(int a1, int a2, int a3, int a4, int a5, int a6, int a7);
};
void E3Cb::combat_place_armies(int a1, int a2, int a3, int a4, int a5, int a6, int a7)
{LOM_UNSHIFTED("src/eng/4ee150_combat_place_armies.cpp: view parted flow: V:__ZN4E3Cb19combat_place_armiesEiiiiiii:u:53938@src/eng/4ee150_combat_place_armies.cpp + 0x0 as V:__ZN3Map17loc_find_of_classEii:e:51288@src/eng/4a8330_loc_find_of_class.cpp"); LOM_UNSHIFTED("src/eng/4ee150_combat_place_armies.cpp: view parted flow: V:__ZN4E3Cb19combat_place_armiesEiiiiiii:u:54609@src/eng/4ee150_combat_place_armies.cpp + 0x0 as V:__ZN3Map17loc_find_of_classEii:e:51288@src/eng/4a8330_loc_find_of_class.cpp");
    int L[0x25];
    ArmyUnit *u1[50];
    ArmyUnit *u2[50];
    int v, hi, e, w;
    int n1, n2, i, k;
    int z;
    ArmyUnit **p1, **p2;
    L[0xd] = 2;
    L[8] = 2;
    L[9] = 1;
    L[10] = 1;
    L[2] = 1;
    L[3] = -1;
    L[5] = -1;
    L[6] = -1;
    L[0xf] = a1;
    v = lom_cld(8, &(table.first_dynamic));
    L[0x12] = a4;
    hi = lom_cld(8, &(table.max_used));
    L[0x10] = a2;
    L[0x11] = a3;
    L[0xb] = 0;
    L[0xc] = 0;
    L[0xe] = -2;
    L[7] = 0;
    L[1] = 0;
    L[4] = 0;
    L[0x13] = a5;
    L[0x14] = a6;
    n1 = 0;
    n2 = 0;
    if (v <= hi) {
        p1 = u1;
        p2 = u2;
        do {
            ArmyUnit *u = map_entity_table.f4f6000(v);
            if (u != 0 && u->class_id == 0 && (~u->flags & 0x100) != 0 && u->f407d70() == 0 && u->f407d60() == 0 && u->f407d80() == 0) {
                int t = u->owner;
                if (t == combat_attacker_player) {
                    n1++;
                    *p1 = u;
                    p1++;
                }
                if (t == combat_defender_player) {
                    *p2 = u;
                    n2++;
                    p2++;
                }
            }
            v++;
        } while (v <= hi);
    }
    memset(&L[0x15], 0, 0x40);
    combat_attacker_army.army_layout_unit_groups();
    f4a8b50(a1, a4);
    if (0 < n1) {
        p1 = u1;
        k = n1;
        do {
            ArmyUnit *u = *p1;
            int c = u->f5ac;
            if (combat_attacker_army.army_unit_index_to_group_position(c, L, &z, 0) == 0) {
                game_script_vm->script_raise_error_message("Calls UnitIndex2GroupPosition");
            } else {
                int m = L[c + 0x15];
                int r = f45a100(L[L[0] + 0xf], L[m + 1] + L[z + 0xb], -(L[z + 7] + L[m + 4]), u->facing());
                r = u->f4ee130(r);
                f4a6dd0(u, u->location, r);
                L[c + 0x15] = m + 1;
            }
            p1++;
            k--;
        } while (k != 0);
    }
    memset(&L[0x15], 0, 0x40);
    combat_defender_army.army_layout_unit_groups();
    f4a8b50(a4, a1);
    if (0 < n2) {
        p2 = u2;
        k = n2;
        do {
            ArmyUnit *u = *p2;
            int c = u->f5ac;
            if (combat_defender_army.army_unit_index_to_group_position(c, L, &z, 0) == 0) {
                game_script_vm->script_raise_error_message("Calls UnitIndex2GroupPosition");
            } else {
                int m = L[c + 0x15];
                int r = f45a100(L[L[0] + 0x12], L[m + 1] + L[z + 0xb], -(L[z + 7] + L[m + 4]), u->facing());
                r = u->f4ee130(r);
                f4a6dd0(u, u->location, r);
                L[c + 0x15] = m + 1;
            }
            p2++;
            k--;
        } while (k != 0);
    }
    int side1 = n1;
    if (n2 != 0) {
        if (0 < n1) {
            p1 = u1;
            do {
                ArmyUnit *u = *p1;
                u->army_set_facing(f4a8b50(u->location, u2[0]->location));
                p1++;
                n1--;
            } while (n1 != 0);
        }
        if (0 < n2 && 0 < side1) {
            p2 = u2;
            do {
                ArmyUnit *u = *p2;
                u->army_set_facing(f4a8b50(u->location, u1[0]->location));
                p2++;
                n2--;
            } while (n2 != 0);
        }
    }
    if (a7 == -1) {
        hi = 10;
        e = 0;
        w = 0x30;
        z = 0x10;
    } else {
        e = f4a6f60(a7, 0x40000);
        if (e == -1) {
            hi = 10;
            e = 0;
            w = 0x30;
            z = 0x10;
        } else {
            z = e % lw;
            e = e / lw;
            hi = e + 2;
            e = e - 2;
            w = z + 2;
            z = z - 2;
        }
    }
    f468320(combat_attacker_army_id, z, w, e, hi, 0, -1);
    f4a9f50();
    f4aac90();
    f4a6470();
    sprite_zorder_draw_all(1);
}
