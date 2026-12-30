#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/c_G9Ct.h"
int __cdecl f504f00(int, int);
struct Qh {
    int f525fc0() __asm__("__ZN5G12Sl7f525fc0Ev");
    void f522000(int *, int *) __asm__("__ZN5G11Sq27unit_get_hit_points_and_maxEPiS0_");
};
struct Qm : G9Ct {
};
struct ArmyH : ArmyA {
    void army_react_404ae0(Entity *t, Entity *u);
};
#ifdef __LP64__
static void army_mark_404ae0(Entity *a, unsigned char bit)
{
    PF(a, unsigned char, 232) |= bit;
}
#define LOM_MARK404(a, bit) army_mark_404ae0(a, bit)
#define LOM_OWNER404(a) ((a)->owner)
#else
#define LOM_MARK404(a, bit) PF(a, unsigned char, 0x78) |= bit
#define LOM_OWNER404(a) PF(a, int, 0x48)
#endif
void ArmyH::army_react_404ae0(Entity *t, Entity *u)
{
    int pb, pa;
    int flag = 0;
    if (t != 0)
        LOM_MARK404(t, 1);
    if (u == 0)
        return;
    if (f504f00(0, 100) > 50)
        return;
    LOM_MARK404(u, 4);
    int r = ((Qh *)&PF(u, char, 384))->f525fc0();
    if (r >= 0) {
        int s = PF(this, int, 0);
        if (s != 0x11) {
            if (s == 0 || s == 1 || r == 0)
                flag = 1;
            if (flag == 0) {
                if (s == 2 && ((ArmyUnit *)u)->f4205e0() != 0) {
                    int found = 0;
                    for (int k = 0; k < 8; k++) {
                        int id = g_state.map.loc_find_id_of_class(g_state.map.neighbours[k + u->location * 8], 0);
                        if (id != -1) {
                            Entity *e = g_state.find(id, 0);
                            if (e != 0 && ((ArmyUnit *)e)->f407d50() == 0 && LOM_OWNER404(e) != LOM_OWNER404(t)) {
                                found = 1;
                                k = 8;
                            }
                        }
                    }
                    if (found == 0)
                        flag = 1;
                }
                if (flag == 0) {
                                        ((Qh *)&PF(u, char, 384))->f522000(&pa, &pb);
                    if (pa * 100 / pb < 20)
                        flag = 1;
                }
            }
        }
    } else {
        int s = PF(this, int, 0);
        if (s == 0 || s == 1)
            flag = 1;
    }
    if (flag == 0)
        return;
    int dir = g_state.map.direction(u->location, t->location);
    if (dir == 8)
        return;
    unsigned char b = PF(u, unsigned char, 232);
    int loc = u->location;
    int x;
    if ((b & 8) == 0) {
        x = dir - 2;
        if (x < 0)
            x = 8 - x;
        b |= 8;
    } else {
        x = dir + 2;
        if (x > 7)
            x = dir - 6;
        b &= 0xf7;
    }
    PF(u, unsigned char, 232) = b;
    int cand = g_state.map.neighbours[x + loc * 8];
    if (((Qm *)&g_state.map)->map_loc_free_for_terrain_mask(cand, PF(u, int, 168)) == 0) {
        int i = 0;
        do {
            if (i != dir) {
                cand = g_state.map.neighbours[i + u->location * 8];
                if (((Qm *)&g_state.map)->map_loc_free_for_terrain_mask(cand, PF(u, int, 168)) != 0)
                    goto done;
            }
            i++;
        } while (i < 8);
        cand = -1;
    }
done:
    if (cand != -1 && cand != loc) {
        lom_cst(8, &(PF(this, int, 0)),  (0x32));
        lom_cst(8, &(PF(this, int, 16)),  (cand));
    }
}
