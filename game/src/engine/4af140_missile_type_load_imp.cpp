#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_cls9_tri.h"
extern int local_player_record_index;
struct V4af140 {
    int v;
    char p[0x3fc];
};
extern V4af140 g_5a8078[];
int f4af2c0(int *, int *, int, void *, int) __asm__("__Z14cls9_tu_4af2c0PiS_ili");
struct T4af140 : Cls9Tri {
    int missile_type_load_imp();
};
int T4af140::missile_type_load_imp()
{
    int v = g_5a8078[local_player_record_index].v;
    int r1 = f4af2c0(&f1c, &f28, f0, f4, v);
    int r2 = f4af2c0(&f20, &f2c, f8, fc, v);
    int r3 = f4af2c0(&f24, &f30, f10, f14, v);
    return r1;
}
