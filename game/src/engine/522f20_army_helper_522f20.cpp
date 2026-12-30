#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern char imp_action_names[];
struct Item522f20 {
    void f49ab90(int) __asm__("__ZN4G6Sn7f49ab90Ei");
    int f49b450(void *, int) __asm__("__ZN4E2Sn7sn_loadEPhPi");
};
struct __attribute__((aligned(8))) Loc522f20 {
    char b[12];
    Loc522f20(const char *s) __asm__("__ZN4G6LsC1EPPc");
};
struct Pool522f20 {
    int graphic_new_imp(void *, Loc522f20 *) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
    Item522f20 *graphic_get_imp(int) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
extern Pool522f20 imp_table;
extern ResMgr g_584ae8x;
extern int sprite_zoom_mode;
extern int g_5aa780b;
struct C522f20 : Entity {
    void f521cd0(Item522f20 *) __asm__("__lom_abi_a2f6a476c4");
    int army_helper_522f20();
};
int C522f20::army_helper_522f20()
{
    if (EF(int, 1072) < 0) {
        void *r = army_helper_523530(sprite_zoom_mode);
        if (!r)
            return -1;
        Loc522f20 loc((const char *)&imp_action_names);
        EF(int, 1072) = imp_table.graphic_new_imp(r, &loc);
        EF(int, 1092) = sprite_zoom_mode;
        Item522f20 *x = imp_table.graphic_get_imp(EF(int, 1072));
        if (x) {
            x->f49ab90(1);
            f521cd0(x);
        }
        return EF(int, 1072);
    }
    int cur = g_5aa780b;
    if (EF(int, 1092) != cur) {
        void *b = army_helper_523530(cur);
        if (!b)
            return -1;
        Item522f20 *y = imp_table.graphic_get_imp(EF(int, 1072));
        if (!y)
            return -1;
        if (!y->f49b450(b, 0))
            return -1;
        f521cd0(y);
        EF(int, 1092) = g_5aa780b;
        g_584ae8x.state_reset_4f6670(y);
    }
    return EF(int, 1072);
}
