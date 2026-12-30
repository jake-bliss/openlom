#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
int __stdcall f4704d0(int a1, int a2, int a3, int a4, unsigned a5, int a6, int a7, int a8)
{
    J1P4704d0 *p = network_session ? ((J1Vt24 *)network_session)->s24(&a1, a2) : 0;
    if (!p)
        return 0;
    J1Sf20 sf;
    sf.s = *p->s;
    sf.s.flags &= ~1;
    sf.s.bits = (unsigned short *)a4;
    sf.s.field004 = p->fc;
    *(int *)a6 = p->fc;
    *(int *)a7 = p->f10;
    unsigned div;
    if (sf.s.flags & 4) {
        *(int *)a8 = 0x10;
        div = p->fc * 2;
    } else {
        *(int *)a8 = 8;
        a6 = p->fc;
        if (a3) {
            int i = 0;
            unsigned char *o = (unsigned char *)a3 + 2;
            do {
                ((J1Rm474e70 *)&g_584ae8)->pixel16_to_rgb((int *)&a8, &a2, &a4, *(unsigned short *)((char *)lom_cld(8, &(p->s->field010)) + i));
                i += 2;
                o += 4;
                o[-6] = (unsigned char)a8;
                o[-5] = (unsigned char)a2;
                o[-4] = (unsigned char)a4;
                o[-3] = 0;
            } while (i < 0x200);
        }
        div = a6;
    }
    sf.s.mode = a5 / div;
    sf.s.f495db0(p, 0, 0);
    return 1;
}
