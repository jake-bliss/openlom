#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/unit_def_row.h"
struct __attribute__((aligned(8))) BufX {
    char b[12];
    void f49dd20(const char *s) __asm__("__ZN4G6LsC1EPPc");
};
struct PoolY {
    int graphic_new_imp(lom_iptr a, BufX *b) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
    LOM_VPI graphic_get_imp(int a) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
struct ItY {
    void f49ab90(int a) __asm__("__ZN4G6Sn7f49ab90Ei");
    int f49b450(lom_iptr a, int b) __asm__("__ZN4E2Sn7sn_loadEPhPi");
};
struct SinkY {
    void f4f6670(ItY *a) __asm__("__ZN5Owner18state_reset_4f6670El");
};
extern PoolY imp_table;
extern int sprite_zoom_mode;
extern char imp_action_names[];
int UnitDefRow::army_helper_523040()
{
    if (h < 0) {
        lom_uptr r = f523620(sprite_zoom_mode);
        if (!r)
            return -1;
        BufX buf;
        buf.f49dd20(imp_action_names);
        h = imp_table.graphic_new_imp(r, &buf);
        stamp = sprite_zoom_mode;
        ItY *it = (ItY *)imp_table.graphic_get_imp(h);
        if (it) {
            it->f49ab90(1);
            f521cd0(it);
        }
        return h;
    }
    int g = sprite_zoom_mode;
    if (stamp != g) {
        lom_uptr e = f523620(g);
        if (!e)
            return -1;
        ItY *it = (ItY *)imp_table.graphic_get_imp(h);
        if (!it)
            return -1;
        if (!it->f49b450(e, 0))
            return -1;
        f521cd0(it);
        stamp = sprite_zoom_mode;
        ((SinkY &)g_584ae8).f4f6670(it);
        return h;
    }
    return h;
}
