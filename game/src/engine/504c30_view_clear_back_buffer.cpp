#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/containers.h"
#include "../../include/lom/types/c_d1fr.h"
struct G10Zj;
struct G10Zv {
#ifdef __LP64__
    char p[7 * 8];
    int (__stdcall *f1c)(G10Zj *, int, int, G6Dds *, void *, int);
#else
    char p[0x1c];
    int (__stdcall *f1c)(G10Zj *, int, int, G6Dds *, int, int);
#endif
};
struct G10Zj { G10Zv *vt; };
struct G10Bu {
    char p[0x684];
    char lom_gap_0[228]; G10Zj *o;
    G6Dds *surf;
    char q[0x22ff4 - 0x68c];
    char lom_gap_1[620]; int on;
    void view_clear_back_buffer();
};
void G10Bu::view_clear_back_buffer()
{
    if (on) {
        G6Pl t(surf);
        ((D1Fr &)t).fill_rect(0, 0, 0x280, 0x1e0, 0);
        o->vt->f1c(o, 0, 0, surf, 0, 0);
    }
}
