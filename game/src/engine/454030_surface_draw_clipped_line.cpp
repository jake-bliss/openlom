#include "../../include/lom/unit.h"
#include <stdlib.h>
#include "../../include/lom/game/core/engine.h"
struct Dds454030 {
    virtual int __stdcall d_dtor();
    virtual int __stdcall d1();
    virtual int __stdcall d2();
    virtual int __stdcall d3();
    virtual int __stdcall d4();
    virtual int __stdcall d5();
    virtual int __stdcall d6();
    virtual int __stdcall d7();
    virtual int __stdcall d8();
    virtual int __stdcall d9();
    virtual int __stdcall d10();
    virtual int __stdcall d11();
    virtual int __stdcall d12();
    virtual int __stdcall d13();
    virtual int __stdcall d14();
    virtual int __stdcall d15();
    virtual int __stdcall d16();
    virtual int __stdcall d17();
    virtual int __stdcall d18();
    virtual int __stdcall d19();
    virtual int __stdcall d20();
    virtual int __stdcall d21();
    virtual int __stdcall d22();
    virtual int __stdcall d23();
    virtual int __stdcall d24();
    virtual int __stdcall lock(int rect, void *desc, int flags, int ev);
    virtual int __stdcall e0();
    virtual int __stdcall e1();
    virtual int __stdcall e2();
    virtual int __stdcall e3();
    virtual int __stdcall e4();
    virtual int __stdcall e5();
    virtual int __stdcall unlock(void *p);
};
extern Dds454030 *win_back_surface;
extern unsigned short *g_5851b8;
extern char g_585238[];
extern unsigned short *ui_locked_surface_pixels;
extern int g_585248;
#ifdef __LP64__
struct Sd454030 {
    unsigned head[10];
    unsigned lo, hi;
};
#endif
void __cdecl surface_draw_clipped_line(int x0, int y0, int x1, int y1, int ci)
{
    int stepy = 1;
    int stepx = 1;
    unsigned short col = g_5851b8[ci];
    win_back_surface->lock(0, g_585238, 1, 0);
#ifdef __LP64__
    unsigned short *surf = (unsigned short *)(((unsigned long)((Sd454030 *)g_585238)->hi << 32) | ((Sd454030 *)g_585238)->lo);
#else
    unsigned short *surf = ui_locked_surface_pixels;
#endif
    int dx = abs(x1 - x0);
    int dy = abs(y1 - y0);
    int pitch = g_585248 >> 1;
    if (x0 > x1)
        stepx = -1;
    if (y0 > y1)
        stepy = -1;
    if (dx > dy) {
        int err = 2 * dy - dx;
        if (dx + 1 > 0) {
            int rowoff = pitch * y0;
            int rowstep = pitch * stepy;
            int cnt = dx + 1;
            do {
                if (err < 0) {
                    err += 2 * dy;
                } else {
                    err += 2 * (dy - dx);
                    y0 += stepy;
                    rowoff += rowstep;
                }
                x0 += stepx;
                if (x0 > 0 && x0 < 0x27f && y0 > 0 && y0 < 0x17f)
                    surf[rowoff + x0] = col;
            } while (--cnt);
        }
    } else {
        int err = 2 * dx - dy;
        if (dy + 1 > 0) {
            int rowoff = pitch * y0;
            int rowstep = pitch * stepy;
            int cnt = dy + 1;
            do {
                if (err < 0) {
                    err += 2 * dx;
                } else {
                    err += 2 * (dx - dy);
                    x0 += stepx;
                }
                y0 += stepy;
                rowoff += rowstep;
                if (x0 > 0 && x0 < 0x27f && y0 > 0 && y0 < 0x17f)
                    surf[x0 + rowoff] = col;
            } while (--cnt);
        }
    }
    win_back_surface->unlock(surf);
}
