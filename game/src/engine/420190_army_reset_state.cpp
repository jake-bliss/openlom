#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"

#include "../../include/lom/types/c_R1k.h"
extern char g_5aa12c[];
extern char combat_attacker_army[];
extern char combat_defender_army[];
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern int local_player_record_index;
extern int combat_attacker_player;
extern R1k g_rec_5a7d90[];
struct Tb {
    int army_unit_index_to_group_position(int, int *, int *, int) __asm__("__ZN4G9Pg33army_unit_index_to_group_positionEiPiS0_i");
};
struct Sub {
    void f4010d0(void *) __asm__("__ZN9Obj4010d024army_reset_order_to_idleEP6Entity");
};
struct Sl {
    void f428680(int, int) __asm__("__ZN4Self18army_helper_428680Eii");
};
struct ArmyH : ArmyUnit {
    void army_reset_state();
    void f4176d0(int) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
};
void ArmyH::army_reset_state()
{
    int i = 0;
    int a;
    int b;
    f5cc = 0;
    this->flags &= 0x99ffffd7;
    f5d0 = 0;
    f5d4 = 0;
    f5d8 = -1;
    f4176d0(0);
    int *sb = (int *)((char *)this + (200));
    lom_cst(8, &(sb[0]),  (1));
    lom_cst(8, &(sb[(2)]),  (-1));
    lom_cst(8, &(sb[(6)]),  (-1));
    ((char *)sb)[(32)] = 0;
    command = 0;
    ((Sub *)sb)->f4010d0(this);
    if (0 < unit_count) {
        char *s = (char *)this + (384);
        do {
            ((Sl *)s)->f428680(id, i);
            int id = *(int *)s;
            char *u;
            if (id >= 0 && id < g_5cd2f0 && g_5cd2f4 != 0)
                u = g_5cd2f4 + ((lom_ix(id * 1000) - 0) / 1000 * 1104 + 0);
            else
                u = 0;
            if ((PF(u, unsigned, 40) & 0x400) == 0)
                PF(this, unsigned, 448) &= 0xffdfffff;
            if ((PF(u, unsigned, 40) & 0x400000) == 0)
                PF(this, unsigned, 448) &= 0xffbfffff;
            if ((PF(u, unsigned, 40) & 0x800000) == 0)
                PF(this, unsigned, 448) &= 0xff7fffff;
            i++;
            s += (120);
        } while (i < unit_count);
    }
    if (((GameState *)&g_5aa12c)->f47c9e0_u(owner) == 0 && owner == g_rec_5a7d90[local_player_record_index].state) {
        char c8[4];
        if (owner == combat_attacker_player) {
            if (((Tb *)&combat_attacker_army)->army_unit_index_to_group_position(f5ac, (int *)c8, &a, 1) != 0) {
                f5d8 = c8[0] + 1;
                return;
            }
        } else {
            if (((Tb *)&combat_defender_army)->army_unit_index_to_group_position(f5ac, (int *)c8, &a, 1) != 0)
                f5d8 = c8[0] + 1;
        }
    }
}
