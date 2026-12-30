#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
extern char map_entity_table[];
void G8Tn::player_enum_heirs(G8Vm *v, unsigned a, int *b)
{
    G8Tab *t = (G8Tab *)&map_entity_table;
    for (G8Ent *e = t->f4fbed0(0); e != 0; e = t->f4fbed0(e)) {
        if (e->v15() == (*(int *)lom_pl_field(this, 0x15a8)) && e->army_is_prisoner() == 0) {
            int i = 0;
            if (0 < *(int *)((char *)e + (152))) {
                char *p = (char *)e + (384);
                do {
                    if (((G8Rv *)p)->unit_is_heir() != 0) {
                        G8Pr e1;
                        e1.a = 1;
                        e1.b = lom_cld(8, &(*(int *)((char *)e + (80))));
                        if (v->cnt != 0) {
                            int n = v->cnt - 1;
                            v->cnt = n;
                            ((G8Pr *)v->st)[n] = e1;
                        } else {
                            *(int *)((char *)v + (248)) = 3;
                            v->f4d4550();
                            *(int *)((char *)v + (248)) = 0;
                            *(int *)((char *)v + (288)) = 0;
                        }
                        G8Pr e2;
                        e2.a = 1;
                        e2.b = i;
                        if (v->cnt != 0) {
                            int n = v->cnt - 1;
                            v->cnt = n;
                            ((G8Pr *)v->st)[n] = e2;
                        } else {
                            *(int *)((char *)v + (248)) = 3;
                            v->f4d4550();
                            *(int *)((char *)v + (248)) = 0;
                            *(int *)((char *)v + (288)) = 0;
                        }
                        v->f4d05e0(a, LOM_SVP(b));
                        int old = v->f6c;
                        v->f6c = v->f70;
                        if (old != 0)
                            return;
                    }
                    i++;
                    p += (120);
                } while (i < *(int *)((char *)e + (152)));
            }
        }
    }
}
