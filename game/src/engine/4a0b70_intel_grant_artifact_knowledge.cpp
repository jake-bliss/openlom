#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
struct LomUNode { int id, f4, f8, fc; unsigned f10; LomUNode *next; };
#endif
void __stdcall intel_grant_artifact_knowledge(int owner, int bit)
{
    EntityTable *t = &g_state.map.table;
    int id = t->first_dynamic;
    int hi = t->max_used;
    for (;;) {
        if (id > hi)
            return;
        Entity *e = t->get(id);
        if (e != 0 && e->class_id == 0 && e->owner == owner) {
            int k = 0;
            if (0 < PF(e, int, 152)) {
#ifdef __LP64__
                char *row = lom_urow(e, 0);
                do {
                    LomUNode *c = (LomUNode *)*lom_uref(row, 0x1c);
                    if (c != 0) {
                        unsigned m = 1 << (bit + 8);
                        do {
                            if ((c->f10 & m) == 0) {
                                c->f10 |= m;
                                return;
                            }
                            c = c->next;
                        } while (c != 0);
                    }
                    k++;
                    row = lom_urow_step(row, 1);
                } while (k < PF(e, int, 152));
#else
                int *s = (int *)((char *)e + 0xe0);
                do {
                    int c = *s;
                    if (c != 0) {
                        unsigned m = 1 << (bit + 8);
                        do {
                            if ((PF(c, unsigned, 0x10) & m) == 0) {
                                PF(c, unsigned, 0x10) |= m;
                                return;
                            }
                            c = PF(c, int, 0x14);
                        } while (c != 0);
                    }
                    k++;
                    s += 0x13;
                } while (k < PF(e, int, 0x4c));
#endif
            }
        }
        id++;
    }
}
