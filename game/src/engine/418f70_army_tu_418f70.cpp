#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
extern Map g_5ae958;
struct R1m {
    int state;
    char pad[0x3fc];
    int sel_get_current_army_id() __asm__("__ZN4G12Z23sel_get_current_army_idEv");
    void f52b6f0(int, int) __asm__("__ZN4E4Ms18mark_select_52b6f0Eij");
};
struct MpZ {
    Map *map_get() __asm__("__ZN4G9Ct7map_getEv");
};
struct ArmyX : ArmyUnit {
    int f420560() __asm__("__ZN4Self14army_tu_420560Ev");
    int f415fd0(ArmyX *) __asm__("__ZN5ArmyW10army_mergeEPS_");
    void f4176d0(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    int f418f30() __asm__("__ZN5ArmyP23army_player_flag_418f30Ev");
};
extern int g_5af174;
struct GS4 : GameState {
    int army_tu_418f70(ArmyX *e, int loc);
};
int GS4::army_tu_418f70(ArmyX *e, int loc)
{
    int flag = 1;
    int a3 = ((MpZ *)e)->map_get()->loc_find_id_of_class(loc, 3);
    int a0 = ((MpZ *)e)->map_get()->loc_find_id_of_class(loc, 0);
    int a1 = ((MpZ *)e)->map_get()->loc_find_id_of_class(loc, 1);
    int a2 = ((MpZ *)e)->map_get()->loc_find_id_of_class(loc, 2);
    if (e->f548 != loc)
        return 0;
    if (e->f420560() && e->owner != PF(this, int, 166400))
        flag = 0;
    Entity *f3 = find(a3, 3);
    Entity *f2 = find(a2, 2);
    ArmyX *f0 = (ArmyX *)find(a0, 0);
    Entity *f1 = find(a1, 1);
    int k = local_player_record_index;
    if (f0 && e->id != f0->id) {
        switch (g_rec_5a8078[k].state) {
        case 2:
        case 5:
        case 6:
            if (e->owner == f0->owner) {
                int same = ((R1m *)g_5a7d90)[k].sel_get_current_army_id() == e->id;
                if (e->f415fd0(f0)) {
                    if (same)
                        ((R1m *)g_5a7d90)[k].f52b6f0(f0->id, 0);
                } else
                    e->f4176d0(0);
                return 1;
            }
            if (flag)
                e->flags |= 0x40000;
            return 1;
        case 3:
            return 1;
        }
    }
    unsigned m = 0x40000;
    int st;
    if (f1) {
        if (PF(f1, int, 168) >= 0) {
            switch (g_rec_5a8078[k].state) {
            case 2:
            case 5:
            case 6:
                if (flag)
                    e->flags |= m;
                break;
            case 3:
                if (PF(f1, unsigned char, 96) & 0x40) {
                    if (e->f418f30()) {
                        int cur = PF(this, int, 29352);
                        if (cur < 0 || cur == f1->id) {
                            PF(this, int, 29352) = ( lom_cld ( 8 , & f1->id ));
                            e->f4176d0(0);
                            e->flags |= 0x4000000;
                            g_5af174 = 0;
                            Entity *x = ((EntityTable *)&map.table)->get(e->id);
                            if (x)
                                g_5ae958.unlink(x, e->location);
                        }
                    }
                }
                break;
            }
        }
        unsigned out;
        if (!map.get_flagword(&out, loc))
            return 1;
        if (!(out & 0xa00000))
            return 1;
        k = local_player_record_index;
    }
    if (f3) {
        st = g_rec_5a8078[k].state;
        if (st == 2)
            goto setf;
        if (st > 4 && st <= 6) {
            if (!flag)
                return 1;
            e->flags |= m;
            return 1;
        }
    }
    if (f2) {
        st = g_rec_5a8078[k].state;
        if (st == 2 || (st > 4 && st <= 6)) {
        setf:
            if (flag)
                e->flags |= m;
            return 1;
        }
    }
    return 0;
}
