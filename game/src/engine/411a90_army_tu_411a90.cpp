#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct ItX;
struct PoolX {
    ItX *graphic_get_imp(int id) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
extern PoolX imp_table;
struct Obj40 {
    char b[0x3c];
    Obj40(ItX *item) __asm__("__ZN4G6SwC1EP4G6Ho");
    ~Obj40(); virtual void scalar_dtor_slot(unsigned);
    void imp_player_set_imp(ItX *item) __asm__("__ZN4G6Sw18imp_player_set_impEP4G6Ho");
    static void *operator new(__SIZE_TYPE__ n) __asm__("__Z16imp_player_allocv");
    static void operator delete(void *p) __asm__("__Z15imp_player_freeP5G7Imp");
char lom_gap_0[60]; };
struct A411a90 : Entity {
    int army_tu_411a90(int id);
};
int A411a90::army_tu_411a90(int id)
{
    ItX *it = imp_table.graphic_get_imp(id);
    Obj40 *p = EF(Obj40 *, 2336);
    if (LOM_P2U(it) <= 0) {
        if (p) {
            lom_delete(p);
            EF(Obj40 *, 2336) = 0;
        }
        return 0;
    }
    if (!p)
        EF(Obj40 *, 2336) = new Obj40(it);
    else
        p->imp_player_set_imp(it);
    return 1;
}
