#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
struct D5Cmb { ArmyUnit *f485080(int id, int k) __asm__("__ZN9GameState11lookup_armyEii"); };
struct D5Ui { void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue"); };
struct D5Sel {
    int f00;
    int f04;
    int f08, f0c, f10;
    int f14;
    int f18;
    void sel_clear_combat_group(char c) __asm__("__ZN6G12Z1122sel_clear_combat_groupEc");
    int sel_handle_combat_group_key(int p);
};
extern EntityTable map_entity_table;
extern D5Cmb g_5aa12c;
extern Map g_5ae958;
extern ResMgr g_5876d0;
extern int map_entity_high_index, g_5ae998, g_5ae9c4;
extern D5Ui *game_script_vm;
extern int select_army_proc, select_army_proc_payload;
int D5Sel::sel_handle_combat_group_key(int p)
{LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: V:__ZN5D5Sel27sel_handle_combat_group_keyEi:e:52407@src/eng/5305b0_sel_handle_combat_group_key.cpp + 0x0 as V:__ZN3Map17loc_find_of_classEii:e:51288@src/eng/4a8330_loc_find_of_class.cpp"); LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: V:__ZN5D5Sel27sel_handle_combat_group_keyEi:e:52407@src/eng/5305b0_sel_handle_combat_group_key.cpp + 0x0 as V:__ZN4E1Ga11combat_initEPi:t1~59:19171@src/eng/45b550_combat_init_45b550.cpp");
    if (g_rec_5a8078[local_player_record_index].state != 3)
        return 0;
    char c = (char)p;
    int hi, id, i;
    int *q;
    if (p >= 1000 && p <= 0x3f1) {
        c = c + 0x18;
        sel_clear_combat_group(c);
        q = &f18;
        for (i = 0x1e; i != 0; i--) {
            ArmyUnit *e = g_5aa12c.f485080(*q, 0x2f);
            if (e != 0 && e->owner == f00)
                e->f5d8 = c;
            q += 3;
        }
        return 1;
    }
    if (p >= 2000 && p <= 0x7d9) {
        c = c + 0x30;
        q = &f18;
        for (i = 0x1e; i != 0; i--) {
            q[-1] = -1;
            q[0] = -1;
            q[1] = 0;
            q += 3;
        }
        hi = map_entity_high_index;
        q = &f14;
        for (id = g_5ae998; id <= hi; id++) {
            ArmyUnit *e = map_entity_table.get_army(id);
            if (e != 0 && e->class_id == 0 && e->owner == f00) {
                e->flags &= 0xffffffdf;
                if (e->f407d50() == 0 && e->f5d8 == (char)(c)) {
                    e->flags |= 0x20;
                    q[1] = lom_cld(8, &(e->id));
                    q[0] = lom_cld(8, &(e->location));
                    e->f34 |= 2;
                    q += 3;
                }
            }
        }
        int t = g_5ae958.map_centroid_flag_406b50(f00);
        int w = g_5ae9c4;
        g_5876d0.v10_call(t % w, t / w, 0x140, 0xc0);
        ((ResMgr *)&g_584ae8)->view_clear_render_buffer();
        ((ResMgr *)&g_584ae8)->view_refresh(1, 0);
    } else if (p >= 3000 && p <= 0xbc1) {
        hi = map_entity_high_index;
        for (id = g_5ae998; id <= hi; id++) {
            ArmyUnit *e = map_entity_table.get_army(id);
            if (e != 0 && e->class_id == 0 && e->owner == f00 && e->f407d50() == 0 && e->f5d8 == (char)(c + 0x48)) {
                q = &f18;
                for (i = 0; i < 0x1e; i++) {
                    if (*q == e->id)
                        goto next;
                    q += 3;
                }
                q = &f18;
                for (i = 0; i < 0x1e; i++) {
                    ArmyUnit *u = g_5aa12c.f485080(*q, 0x2f);
                    if (u == 0 || u->owner != f00 || u->f407d50() != 0) {
                        e->flags |= 0x20;
                        ((int *)this)[(i + 2) * 3] = lom_cld(8, &(e->id));
                        ((int *)this)[i * 3 + 5] = lom_cld(8, &(e->location));
                        e->f34 |= 2;
                        break;
                    }
                    q += 3;
                }
            }
        next:;
        }
    } else {
        if (p < 4000 || p > 0xfa9)
            return 0;
        q = &f18;
        for (i = 0x1e; i != 0; i--) {
            q[-1] = -1;
            q[0] = -1;
            q[1] = 0;
            q += 3;
        }
        hi = map_entity_high_index;
        q = &f18;
        // The exe also stores each location at line [id] of this 30-line table (53093a); ids start at 200, so it only ever hit other data.
        for (id = g_5ae998; id <= hi; id++) {
            ArmyUnit *e = map_entity_table.get_army(id);
            int *nq = q;
            if (e != 0 && e->class_id == 0 && e->owner == f00) {
                e->flags &= 0xffffffdf;
                if (e->f407d50() == 0 && e->f5d8 == (char)(c + 0x60)) {
                    nq = q + 3;
                    e->flags |= 0x20;
                    q[0] = lom_cld(8, &(e->id));
                    e->f34 |= 2;
                }
            }
            q = nq;
        }
    }
    game_script_vm->f4d05e0(select_army_proc, LOM_GPAY(select_army_proc_payload));
    return 1;
}
