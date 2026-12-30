#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_formation.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/nfield.h"
struct LfPair {
    int a, b;
};
struct LfB : BldgC {
    int f43e820(int **out, int a, int b, int c) __asm__("__ZN4Self27building_check_upgrade_costEPP3Reciii");
    LfPair *f43e680(LfPair *r, int a) __asm__("__ZN5BldgH13bldg_site_posEPii");
};
struct LfMp : Map {
    int f4a51c0(LfPair p) __asm__("__lom_abi_c22c75c4db");
};
struct LfTS : Entity {
    int tsprite_tu_5102e0(int a1, int a2, int pl, int a4, int a5);
};
int LfTS::tsprite_tu_5102e0(int a1, int a2, int plp, int a4, int a5)
{
    LfTS *self = this;
    int x;
#ifdef __LP64__
    int *cost = 0;
#else
    int *&cost = (int *&)plp;
#endif
    if (tsprite_50f7b0(&x)) {
        int lk = LOM_LINKINT(get_link());
        int pl = plp;
        if (pl == lk || pl < 0) {
            int k = map_entity_table.f452a50(x);
            if (k != -1) {
                Entity *c = g_state.find(k, 3);
                if (c && (LOM_LINKIDX(c->get_link()) == pl || pl < 0)) {
                    cost = 0;
                    LfB *o = (LfB *)new BldgC(pl, (*(int *)((char *)(void *)((lom_iptr)(c) | 0) + (188))), a4, a1, a2, c->id, c->id, c->id);
                    if (o) {
                        if (pl > -1 && !o->f43e820(&cost, a1, a2, pl)) {
                            lom_delete(o);
                            return 0;
                        }
                        {
                            o->vslot11();
                            lom_cst(8, &(o->loc1c),  (lom_cld(8, &(self->location))));
                            int loc;
                            {
                                LfPair tmp;
#ifdef __clang__
                                o->f43e680(&tmp, a1);
                                loc = ((LfMp *)&g_state.map)->f4a51c0(tmp);
#else
                                loc = ((LfMp *)&g_state.map)->f4a51c0(*o->f43e680(&tmp, a1));
#endif
                            }
                            lom_cst(8, &(o->loc1c),  (loc));
                            int r = g_state.map.insert_entity((Entity *)o, loc);
                            if (pl > -1) {
                                Player *p = (pl >= 0 && pl < 16) ? &g_state.players[pl] : 0;
                                
                                (*(int *)((char *)(void *)((lom_iptr)(c) | 0) + (328))) -= cost[3] >> 8;
                                OG_FLD(p, 3392) -= cost[4];
                                OG_FLD(p, 5920) |= 0x40;
                                OG_FLD(p, 3400) -= cost[5];
                                OG_FLD(p, 5920) |= 0x40;
                                OG_FLD(p, 3404) -= cost[6];
                                OG_FLD(p, 5920) |= 0x40;
                            }
                            ((GameStateB9 *)&g_state)->f4869d0(pl);
                            ScriptValue *cb = (ScriptValue *)((char *)&g_state + (128));
                            if ((char)cb->tag) {
                                VM_PUSH_LOCALVAL(g_vm_5a7b78, 1, r);
                                g_vm_5a7b78->exec_value_sv(*cb);
                            }
                            return 1;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
