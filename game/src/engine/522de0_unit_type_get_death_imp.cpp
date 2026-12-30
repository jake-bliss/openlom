#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
struct __attribute__((aligned(8))) BufX {
    char b[12];
    void f49dd20(const char *s) __asm__("__ZN4G6LsC1EPPc");
};
struct PoolY {
    int graphic_new_imp(lom_iptr a, BufX *b) __asm__("__ZN8G6ImpArr15graphic_new_impEll");
    LOM_VPI graphic_get_imp(int a) __asm__("__ZN8G6ImpArr15graphic_get_impEi");
};
struct ItY {
    int f49b450(lom_iptr a, int b) __asm__("__ZN4E2Sn7sn_loadEPhPi");
};
struct SinkY {
    void f4f6670(ItY *a) __asm__("__ZN5Owner18state_reset_4f6670El");
};
extern PoolY imp_table;
extern int sprite_zoom_mode;
extern char imp_action_names[];
struct __attribute__((aligned(8))) SlotZ {
    char p[0x3c8];
    char lom_gap_0[100]; int h;
    char q[0x3dc - 0x3cc];
    int stamp;
    lom_uptr f523440(int s) __asm__("__ZN4Self29unit_type_eval_death_imp_fileEi");
    void f521cd0(ItY *it) __asm__("__lom_abi_a2f6a476c4");
    int unit_type_get_death_imp();
};
int SlotZ::unit_type_get_death_imp()
{
    if (h < 0) {
        lom_uptr r = f523440(sprite_zoom_mode);
        if (!r)
            return -1;
        stamp = sprite_zoom_mode;
        BufX buf;
        buf.f49dd20(imp_action_names);
        h = imp_table.graphic_new_imp(r, &buf);
        ItY *it = (ItY *)imp_table.graphic_get_imp(h);
        if (it)
            f521cd0(it);
        return h;
    }
    int g = sprite_zoom_mode;
    if (stamp != g) {
        lom_uptr e = f523440(g);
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
