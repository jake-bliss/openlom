#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
extern char new_location_proc[];
extern char g_5a7be8[];
#define E(p, o) (*(int *)((char *)(p) + (o)))
int __stdcall merge_ents_4c2c80(int *p)
{
    G8Gst *gs = (G8Gst *)&g_5aa12c;
    G8Ent *a = gs->f482ac0(p[0], 0);
    G8Ent *b = (G8Ent *)gs->f485080((LOM_UNSHIFTED("src/eng/4c2c80_merge_ents_4c2c80.cpp:10: []: object of unknown layout"), p[1]), 0x2f);
    if (a != 0 && b != 0) {
        if (a->army_has_prisoners() != 0) {
            G8Ent *c = gs->f482ac0(E(a, 2376), 0);
            if (c != 0)
                c->army_restore_from_prisoner();
        }
        int w = E(a, 144);
        lom_iptr ro = *(int *)&local_player_record_index << 10;
        if (w == *LOM_I2P(int *, ro + LOM_P2I(&g_5a7d90)) && E(a, 80) == (LOM_I2P(G8Rc *, ro + LOM_P2I(&g_5a7d90)))->f52d160()) {
            (LOM_I2P(G8Rc *, (*(int *)&local_player_record_index << 10) + LOM_P2I(&g_5a7d90)))->selection_clear();
            int y = *(int *)&g_5a7be8;
            int x = *(int *)&new_location_proc;
#ifdef __LP64__
            (*(G8Vm **)&game_script_vm)->f4d09a0(x, LOM_SVSTORED(*(int *)&g_5a7be8), 0);
#else
            (*(G8Vm **)&game_script_vm)->f4d09a0(x, LOM_SVI32(y), 0);
#endif
        }
        int i = 0;
        if (a->f506100() != 0) {
            E(a, 2400) = i;
            lom_cst(8, &(PF(a, int, 96)),  (PF(a, int, 96) & 0xdfffffff));
        }
        if (0 < E(a, 152)) {
            G8Rv *q = (G8Rv *)((char *)a + (384));
            do {
                if (q->f525fc0() == -1) {
                    if (a->f4164e0(i, 1) != 0)
                        return 0;
                } else {
                    i++;
#ifdef __LP64__
                    q = (G8Rv *)lom_slot4c_nextp((char *)q);
#else
                    q = (G8Rv *)((char *)q + 0x4c);
#endif
                }
            } while (i < E(a, 152));
        }
        if (b->army_has_prisoners() != 0) {
            G8Ent *c = gs->f482ac0(E(b, 2376), 0);
            if (c != 0) {
                c->f4c23b0((char *)a);
                gs->f416400(E(a, 80));
                c->v11();
                c->f420630();
                c->f410af0(-1);
                b->f420630();
                a = c;
            }
        } else {
            a->v11();
            a->f420630();
            a->army_make_prisoner_of((char *)b);
            a->f410af0(-1);
            b->army_set_held_prisoner((char *)a);
            b->f420630();
        }
        if (a != 0 && a->f416a30() != 0)
            gs->army_send_execute_prisoners(PF(b, int, 80), PF(a, int, 80));
        return 1;
    }
    return 0;
}
