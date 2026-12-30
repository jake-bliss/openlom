#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/file_windows.h"
extern unsigned char g_573318[];
extern int g_5ac500;
extern char g_5ac4d8[];
struct E3Ent {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    char p04[0x1c - 4];
    char lom_gap_0[24]; int loc;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; char p2c[4];
    char lom_gap_4[4]; int flags;
    char lom_gap_5[4]; char p34[0x44 - 0x34];
    char lom_gap_6[16]; int f44;
    char lom_gap_7[4]; char p48[0x54 - 0x48];
    char lom_gap_8[12]; int f54;
    void f420630() __asm__("__ZN5ArmyH18army_eval_strengthEv");
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
};
struct E3Iter {
    E3Ent *f4fbed0(E3Ent *prev) __asm__("__ZN5G10Ls22entity_table_next_armyEP5G10Fe");
};
extern E3Iter map_entity_table;
extern GameState g_5aa12c;
struct E3Cb {
    char p00[0x20];
    char lom_gap_0[32]; Map *map;
    void cmb_step_moves_4fc2a0();
};
void E3Cb::cmb_step_moves_4fc2a0()
{
    E3Ent *e = map_entity_table.f4fbed0(0);
    while (e) {
        if (e->flags & 0x400) {
            int alt = -1;
            e->f420630();
            lom_cst(8, &(e->flags),  (e->flags & 0xfffffbff));
            int i;
            int loc;
            for (i = 0; i < 8; i++) {
                loc = map->neighbours[((g_573318[(lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5714712 + lom_ix(i)) - 5742980)] + e->f44) & 7) + e->loc * 8];
                if (map->map_loc_free_for_terrain_mask(loc, e->f54))
                    break;
                if (alt != -1)
                    alt = map->map_nearest_free_loc(loc, e->f54);
            }
            if (i < 8) {
                if (e->flags & 0x1c00000) {
                    e->army_exit_site();
                    map->move_obj(e, e->loc, loc);
                    g_5ac500 = lom_cld(8, &(e->f28));
                    g_5aa12c.rec_copy_45d090(g_5ac4d8);
                    e->v11();
                } else {
                    map->move_obj(e, e->loc, loc);
                    e->v11();
                }
            } else if (alt != -1) {
                if (e->flags & 0x1c00000) {
                    e->army_exit_site();
                    map->move_obj(e, e->loc, alt);
                    g_5ac500 = lom_cld(8, &(e->f28));
                    g_5aa12c.rec_copy_45d090(g_5ac4d8);
                } else {
                    map->move_obj(e, e->loc, alt);
                }
                e->v11();
            }
        }
        e = map_entity_table.f4fbed0(e);
    }
}
