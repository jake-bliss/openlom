#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g3efind.h"
struct G1AM6D : Map {
    void player_enum_armies_not_in_use(int pl, unsigned p4, int *p5, G1AVm *vm);
};
void G1AM6D::player_enum_armies_not_in_use(int pl, unsigned p4, int *p5, G1AVm *vm)
{
    LOM_SLOT_DECL(vm)
    Player *p = (pl < 0 || pl >= 16) ? 0 : &g_state.players[pl];
    if (p != 0 && (char *)p + (5928) != 0) {
        int hi = table.max_used;
        G1AVm *v = vm;
        for (int i = table.first_dynamic; i <= hi; i++) {
            Entity *e = g_state.map.table.get(i);
            if (e != 0 && e->class_id == 0 && ((ArmyUnit *)e)->f407d50() == 0 && ((ArmyUnit *)e)->f420620() == 0 && e->owner == pl && ((G3EFind *)((char *)p + ( 5928 )))->list_find_id(LOM_SLOT_ADDR(vm), i) != 0 && LOM_SLOT(vm) < 0) {
                G1AVm::G1AVmSv s2;
                s2.tag = 1;
                s2.i = lom_cld(8, &(e->id));
                if (v->sp != 0) {
                    G1AVm::G1AVmSv *s = v->stack;
                    int n = v->sp - 1;
                    v->sp = n;
                    s[n] = s2;
                } else {
                    v->err = 3;
                    v->f4d4550();
                    v->err = 0;
                    v->aux = 0;
                }
                v->f4d05e0(p4, p5);
                int t = v->w6c;
                v->w6c = v->w70;
                if (t != 0) return;
            }
        }
    }
}
