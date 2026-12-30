#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
extern char g_587954[];
#endif
struct G11Sb {
    int f495370(lom_iptr) __asm__("__ZN4D4Pl20surface_load_pictureEPKc");
};
struct G11Lg {
    char pad[0x284];
    G11Sb sub;
    int f4bfd30(int) __asm__("__ZN4G8Tn7f4bfd30Ei");
    int f512240(lom_iptr) __asm__("__ZN5G11Lt21pal_load_light_tablesEl");
    int pal_build_default_light_table() __asm__("__ZN5E4Pal29pal_build_default_light_tableEv");
    int f5122a0(int) __asm__("__ZN5G11Ls21pal_save_light_tablesEPKc");
    int pal_change_texture_light_tables(lom_iptr a, int b);
};
int G11Lg::pal_change_texture_light_tables(lom_iptr a, int b)
{
#ifdef __LP64__
    int r = ((G11Sb *)&g_587954)->f495370(a);
#else
    int r = sub.f495370(a);
#endif
    if (!r)
        return r;
    int h = f4bfd30((int)a);
    r = f512240(h);
    if (!r) {
        r = pal_build_default_light_table();
        f5122a0(h);
    }
    return r;
}
