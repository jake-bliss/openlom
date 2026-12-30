#include "../../include/lom/unit.h"
extern int g_5a8078[];
#include "../../include/lom/lp64.h"
extern int local_player_record_index;
extern int select_army_proc, select_army_proc_payload;
extern signed char military_selection_mode;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/entity.h"
#include "../../include/lom/types/army_unit.h"
struct __attribute__((aligned(8))) E4Ub : ArmyUnit {
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f407d80() __asm__("__ZN4G1BT22army_flag_bit11_407d80Ev");
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    void f41ed80(int v) __asm__("__ZN7A41ed8016army_play_speechEi");
    void *f431160(int v) __asm__("__ZN16G2aSlotArr43116027ui_find_first_active_431160Ei");
};
struct E4Gs {
    E4Ub *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii");
};
struct E4Cf {
    int f505a70() __asm__("__Z15ui_is_ctrl_downv");
    int f505a90() __asm__("__Z16ui_is_shift_downv");
};
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/game/records/EntityClass.h"
#include "../../include/lom/game/records/PathMark.h"
#include "../../include/lom/types/aux_base.h"
#include "../../include/lom/types/entity_table.h"
#include "../../include/lom/types/entity_table.h"
struct __attribute__((aligned(8))) E4Mg : EntityTable {
    E4Ub *f4f6000(int i) __asm__("__ZN11EntityTable3getEi");
};
struct E4Us {
    int f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct E4Re {
    int a, key, c;
};
struct E4Ms {
    char p00[0x14];
    E4Re r[30];
    E4Ub *f52be20() __asm__("__ZN4D2Bq7bt_pickEv");
    void selection_clear() __asm__("__ZN5G12Bt15selection_clearEv");
    int mark_select_52b6f0(int id, unsigned fl);
};
extern E4Gs g_5aa12c;
extern E4Cf g_584ae8;
extern E4Mg map_entity_table;
extern E4Us *game_script_vm;
int E4Ms::mark_select_52b6f0(int id, unsigned fl)
{
    struct { int n; int hi; E4Ub *u; unsigned cnt; E4Ms *self; int list[30]; short z[15]; } L;
    unsigned mode;
    L.self = this;
    for (int q = 0; q < 15; q++)
        L.z[q] = 0;
    L.u = g_5aa12c.f485080(id, 0x3f);
    if (L.u == 0)
        return 0;
    if (g_584ae8.f505a70() == 0 && g_584ae8.f505a90() == 0)
        selection_clear();
    if (g_5a8078[local_player_record_index * 0x100] == 3) {
        if (g_584ae8.f505a70() != 0)
            mode = 1;
        else if (g_584ae8.f505a90() != 0)
            mode = 2;
        else {
            switch (military_selection_mode) {
            case 0:
                mode = 2;
                break;
            case 1:
                mode = 4;
                break;
            case 2:
                mode = 2 - ((fl & 0x100) != 0);
                break;
            default:
                mode = L.cnt;
            }
        }
    } else
        mode = 0;
    L.hi = map_entity_table.max_used;
    int lo = map_entity_table.first_dynamic;
    if ((mode & 0xfffffffe) == 0) {
        L.u->flags |= 0x20;
        int i = 0;
        while (L.self->r[i].key != -1) {
            i++;
            if (i >= 0x1e)
                break;
        }
        if (i >= 0x1e)
            i = 0;
        L.self->r[i].a = lom_cld(8, &(L.u->location));
        L.self->r[i + 2 - 2].key = id;
        L.self->r[i].c = 0;
    } else {
        L.cnt = 0;
        if ((mode & 2) != 0) {
            L.n = 0;
            int k;
            for (k = lo; k <= L.hi; k++) {
                E4Ub *e = map_entity_table.f4f6000(k);
                if (e != 0 && e->class_id == 0 && (g_5a8078[local_player_record_index * 0x100] != 3 || e->f407d50() == 0) &&
                    e->owner == L.u->owner && e->f5ac == L.u->f5ac) {
                    L.n++;
                    L.list[L.n - 1] = lom_cld(8, &(e->id));
                }
            }
            int j;
            for (j = 0; j < L.n; j++) {
                int i = 0;
                while (i < 0x1e) {
                    if (L.self->r[i].key == -1)
                        break;
                    if (L.self->r[i].key == L.list[j])
                        L.list[j] = -1;
                    i++;
                }
                if (L.list[j] != -1 && i < 0x1e) {
                    E4Ub *e = map_entity_table.f4f6000(L.list[j]);
                    if (e != 0 && e->class_id == 0) {
                        e->f34 |= 2;
                        e->flags |= 0x20;
                        L.self->r[i].a = lom_cld(8, &(e->location));
                        L.self->r[i].key = lom_cld(8, &(e->id));
                        L.self->r[i].c = 0;
                    }
                }
            }
            E4Ub *t = L.self->f52be20();
            if (t != 0 && t->f407d80() == 0 && t->army_is_prisoner() == 0)
                t->f41ed80(0x17);
        } else if ((mode & 4) != 0) {
            L.n = 0;
            L.cnt = -1;
            int k;
            for (k = lo; k <= L.hi; k++) {
                E4Ub *e = map_entity_table.f4f6000(k);
                if (e != 0 && e->class_id == 0 && e->owner == L.u->owner && e->id == id) {
                    L.cnt = k;
                    break;
                }
            }
            if ((int)L.cnt >= lo) {
                for (k = L.cnt; k >= lo; k--) {
                    E4Ub *e = map_entity_table.f4f6000(k);
                    if (e != 0 && e->class_id == 0 && e->owner == L.u->owner) {
                        L.list[L.n] = k;
                        L.n++;
                        if (L.n >= 0x1e)
                            goto done;
                        if (e->f431160(0) != 0)
                            break;
                    }
                }
            }
            for (k = L.cnt + 1; k <= L.hi; k++) {
                E4Ub *e = map_entity_table.f4f6000(k);
                if (e != 0 && e->class_id == 0 && e->owner == L.u->owner) {
                    if (e->f431160(0) != 0)
                        break;
                    L.list[L.n] = k;
                    L.n++;
                    if (L.n >= 0x1e)
                        break;
                }
            }
        done:
            L.cnt = 0;
            int j;
            for (j = 0; j < L.n; j++) {
                E4Ub *e = map_entity_table.f4f6000(L.list[j]);
                if (e != 0 && e->class_id == 0) {
                    e->f34 |= 2;
                    e->flags |= 0x20;
                    L.self->r[L.cnt].a = lom_cld(8, &(e->location));
                    L.self->r[L.cnt].key = lom_cld(8, &(e->id));
                    L.self->r[L.cnt].c = 0;
                    L.cnt++;
                    if ((int)L.cnt >= 0x1e)
                        break;
                }
            }
        }
    }
    game_script_vm->f4d05e0(select_army_proc, LOM_GPAY(select_army_proc_payload));
    return 1;
}
