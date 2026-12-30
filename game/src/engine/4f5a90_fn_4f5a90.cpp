#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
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
struct Q4f5a90 {
    int fn_4f5a90(int id);
};
int Q4f5a90::fn_4f5a90(int id)
{
    ItX *it = imp_table.graphic_get_imp(id);
    if (!it)
        return 0;
    Obj40 *p = EF(Obj40 *, 88);
    if (!p)
        EF(Obj40 *, 88) = new Obj40(it);
    else
        p->imp_player_set_imp(it);
    return 1;
}
