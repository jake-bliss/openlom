#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/army_orders_tsprite.h"
#include "../../include/lom/types/terrain_sprite.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/stride.h"
static_assert(sizeof(SpEl) == LOM_TSPRITE_BYTES, "tsprite stride");
#endif
extern GameStateB9 g_5aa12c;
int Sp60::tsprite_load(void *fp)
{
    void *f = fp;
    if (PF(this, Obj6 *, 176) != 0) {
        lom_delete(PF(this, Obj6 *, 176));
        PF(this, Obj6 *, 176) = 0;
    }
    f4f6b00(f);
    do { int lom_t = 0; eng_fread(&lom_t, 4, 1, (f)); lom_cst(8, &((tspr(this).f48)),  (lom_t)); } while (0);
    if (g_5aa12c.f0 >= 0x62) {
        eng_fread(&tspr(this).f4c, 1, 1, f);
        eng_fread(&tspr(this).f4d, 1, 1, f);
    } else {
        int junk;
        eng_fread(&junk, 4, 1, f);
        eng_fread(&junk, 4, 1, f);
        tspr(this).f4c = (char)0xff;
        tspr(this).f4d = 1;
    }
    if (g_5aa12c.f0 >= 0x36) {
        do { int lom_t = 0; eng_fread(&lom_t, 4, 1, (f)); lom_cst(8, &((tspr(this).f54)),  (lom_t)); } while (0);
        int junk;
        eng_fread(&junk, 4, 1, f);
        if (*(volatile int *)&junk != 0) {
            ArmyC *a = new ArmyC;
            tspr(this).f58 = a;
            ((ArmyRd *)a)->f4122a0(f);
        }
    }
    if (g_5aa12c.f0 >= 0x4a)
        eng_fread(&tspr(this).f5c, 4, 1, f);
    if (g_5aa12c.f0 >= 0x60)
        eng_fread(&tspr(this).f44, 1, 1, f);
    if (g_5aa12c.f0 >= 0x66) {
        do { short lom_t = 0; eng_fread(&lom_t, 2, 1, (f)); (tspr(this).f4e) = lom_t; } while (0);
        if (tspr(this).f50 != 0) {
            delete[] tspr(this).f50;
            tspr(this).f50 = 0;
        }
        short n = tspr(this).f4e;
        if (n > 0) {
            tspr(this).f50 = new SpEl[n];
            if (tspr(this).f50 == 0)
                return 0;
            for (int i = 0; i < tspr(this).f4e; (i)++) {
                int flag;
                SpEl *el = tspr(this).f50;
                eng_fread(&el[i].a, 4, 1, f);
                eng_fread(&tspr(this).f50[i].b, 4, 1, f);
                eng_fread(&flag, 4, 1, f);
                if (flag != 0) {
                    tspr(this).f50[i].c = new ArmyC;
                    if (tspr(this).f50[i].c == 0)
                        return 0;
                    ((ArmyRd *)tspr(this).f50[i].c)->f4122a0(f);
                } else {
                    tspr(this).f50[i].c = 0;
                }
            }
        }
    }
    return 1;
}
