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
    void f49ab90(int a) __asm__("__ZN4G6Sn7f49ab90Ei");
    int f49b450(lom_iptr a, int b) __asm__("__ZN4E2Sn7sn_loadEPhPi");
};
struct SinkY {
    void f4f6670(ItY *a) __asm__("__ZN5Owner18state_reset_4f6670El");
};
extern PoolY imp_table;
extern int sprite_zoom_mode;
extern char imp_action_names[];
extern char g_55cd50[];
struct SlotZ {
    char p[0x4c];
    int sel;
    char p50[0x3c4 - 0x50];
    int h;
    char q[0x3d8 - 0x3c8];
    int stamp;
    lom_uptr f523350(int s) __asm__("__ZN4D2Rl30unit_type_eval_shadow_imp_fileEi");
    void f521cd0(ItY *it) __asm__("__lom_abi_a2f6a476c4");
    int unit_type_get_shadow_imp();
};
int SlotZ::unit_type_get_shadow_imp()
{
    if (EF(int, 1064) < 0) {
        lom_uptr r = f523350(sprite_zoom_mode);
        if (!r)
            return -1;
        if (EF(int, 152) >= 0) {
            BufX buf;
            buf.f49dd20(g_55cd50);
            EF(int, 1064) = imp_table.graphic_new_imp(r, &buf);
        } else {
            BufX buf;
            buf.f49dd20(imp_action_names);
            EF(int, 1064) = imp_table.graphic_new_imp(r, &buf);
        }
        EF(int, 1084) = sprite_zoom_mode;
        ItY *it = (ItY *)imp_table.graphic_get_imp(EF(int, 1064));
        if (it) {
            it->f49ab90(1);
            f521cd0(it);
        }
        return EF(int, 1064);
    }
    int g = sprite_zoom_mode;
    if (EF(int, 1084) != g) {
        lom_uptr e = f523350(g);
        if (!e)
            return -1;
        ItY *it = (ItY *)imp_table.graphic_get_imp(EF(int, 1064));
        if (!it)
            return -1;
        if (!it->f49b450(e, 0))
            return -1;
        f521cd0(it);
        EF(int, 1084) = sprite_zoom_mode;
        ((SinkY &)g_584ae8).f4f6670(it);
        return EF(int, 1064);
    }
    return EF(int, 1064);
}
