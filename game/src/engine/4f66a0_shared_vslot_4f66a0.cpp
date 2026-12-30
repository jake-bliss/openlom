#include "../../include/lom/unit.h"
#ifdef __LP64__
extern "C" void lom_dbg_tn(const char *, long, long, long, long);
#endif
extern int g_5aeef4;
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/game/records/EntityClass.h"
#include "../../include/lom/types/entity.h"
#include "../../include/lom/game/records/PathMark.h"
#include "../../include/lom/types/aux_base.h"
#include "../../include/lom/types/entity_table.h"
#include "../../include/lom/types/entity_table.h"
struct V4f66a0 {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual int a6(int);
};
struct T4f66a0 : EntityTable {
    int shared_vslot_4f66a0(int a);
};
int T4f66a0::shared_vslot_4f66a0(int a)
{
    int r;
    int i;
    if (slots == 0)
        return 0;
    r = 0;
    for (i = 0; i <= max_used; i++) {
        Entity *e = slots[i];
        if (e != 0) {
            if (!(e->flags & 1))
                r |= reinterpret_cast<V4f66a0 *>(e)->a6(a);
            else {
#ifdef __LP64__
                lom_dbg_tn("sh", lom_cld(8, &(e->flags)), i, 0, 0);
#endif
                g_5aeef4 = 1;
            }
        }
    }
    for (i = 0; i <= max_used; i++) {
        Entity *e = slots[i];
        if (e != 0)
            e->flags &= ~1u;
    }
    return r;
}
