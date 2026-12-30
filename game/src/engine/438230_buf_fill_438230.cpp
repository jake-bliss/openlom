#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/game/net/message_buffer.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
int G2BQ::f438230(G2BArmyS *ar, int p2, int p3, unsigned mask)
{
    int i = 0;
    if (ar->n < 1)
        return 1;
#ifdef __LP64__
    char *row = lom_urow(ar, 0);
#else
    int *p = (int *)((char *)ar + 0xcc);
#endif
    do {
        if (mask & (1 << i)) {
            struct { int pad0; int pad1; G2BRec rec; } L;
            G2BRec &rec = L.rec;
            int id = ar->id;
            rec.a = id;
            rec.b = i;
#ifdef __LP64__
            G2BSlotS *s = (G2BSlotS *)row;
            if ((*lom_uword(row, 0x24) & 8) == 0)
                rec.c = *lom_uword(row, 8);
            else {
                *lom_uword(row, 0x24) &= ~8;
                G2BEntU *e = s->f521e00();
                if (e == 0) {
                    *lom_uword(row, 8) = 1;
                    rec.c = 1;
                } else if ((char)e->f104 == 6 && (e->f104 & 0x100) == 0)
                    rec.c = s->f522080(e, id, i);
                else {
                    *lom_uword(row, 8) = 1;
                    rec.c = 1;
                }
            }
#else
            G2BSlotS *s = (G2BSlotS *)(p - 2);
            if ((p[7] & 8) == 0)
                rec.c = *p;
            else {
                p[7] &= ~8;
                G2BEntU *e = s->f521e00();
                if (e == 0) {
                    *p = 1;
                    rec.c = 1;
                } else if ((char)e->f104 == 6 && (e->f104 & 0x100) == 0)
                    rec.c = s->f522080(e, id, i);
                else {
                    *p = 1;
                    rec.c = 1;
                }
            }
#endif
            rec.d = p2;
            int ok;
            if (s->f529140() == 0)
                ok = b.ai_cand_list_push((int *)&rec);
            else
                ok = a.ai_cand_list_push((int *)&rec);
            if (ok == 0)
                return 0;
        }
        i++;
#ifdef __LP64__
        row = lom_urow_step(row, 1);
#else
        p += 0x13;
#endif
    } while (i < ar->n);
    return 1;
}
