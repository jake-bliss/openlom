#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/c_g4cgfx.h"
#include "../../include/lom/types/c_g4cclip.h"
#ifdef __LP64__
#define LockH void *
#else
#define LockH int
#endif
extern char *map_cells;
extern int g_5aeb88;
extern char *g_5aeb84;
extern int g_5aec3c;
#ifdef __LP64__
#define TexT long
#define TEXOFF(x) ((long)(int)(x))
#else
#define TexT int
#define TEXOFF(x) (x)
#endif
struct Vx512 { int a[5]; };
struct Sn512 {
    LockH display_lock_render_buffer() __asm__("__ZN6G4CGfx26display_lock_render_bufferEv");
    void f500650(Rect4) __asm__("__lom_abi_9092bb7100");
    void display_unlock_render_buffer(LockH) __asm__("__ZN6G4CGfx28display_unlock_render_bufferEPi");
};
struct Cl512 : G4CClip {};
extern Cl512 g_5a7a14;
struct Sc512 {
    char p00[0x220];
#ifdef __LP64__
    char lom_gap_0[8]; int (*fn)(void *, int, int, Rect4);
#else
    int (Sc512::*fn)(int, int, Rect4);
#endif
    void tri_draw_textured_lit(LockH, Vx512 *, Vx512 *, Vx512 *, TexT);
    void fn_512350(int x, int y);
};
#ifdef __LP64__
#define VIEW_FN(x, y, r) fn(this, x, y, r)
#else
#define VIEW_FN(x, y, r) (this->*fn)(x, y, r)
#endif
void Sc512::fn_512350(int x, int y)
{
    Rect4 q;
    q.a = -EF(int, 512);
    q.b = -EF(int, 516);
    q.c = EF(int, 496) * 2 - EF(int, 512) + 0x27f;
    q.d = EF(int, 500) * 2 - EF(int, 516) + 0x17f;
    int k = VIEW_FN(x, y, q);
    if (k < 0) return;
    LockH h = ((Sn512 &)g_584ae8).display_lock_render_buffer();
    if (h == 0) {
        EF(int, 131832) = 1;
        return;
    }
    char *cp = map_cells + (EF(int, 131824) * y + x) * 8;
    int cv = *(short *)cp;
    int *t;
    if (cv >= 0 && cv < g_5aeb88)
        t = (int *)(g_5aeb84 + cv * 16);
    else
        t = 0;
    Vx512 V[4];
    if (t != 0) {
        int **rows = EF(int **, 131800);
        int *tx = &EF(int, 568);
        int *ty = &EF(int, 604);
        V[0].a[0] = (*(short *)((char *)rows[y] + x * 8) + tx[k] + EF(int, 512)) << 16;
        V[0].a[1] = (*(short *)((char *)rows[y] + x * 8 + 2) + ty[k] + EF(int, 516)) << 16;
        V[0].a[4] = *(int *)((char *)rows[y] + x * 8 + 4);
        int x8 = x * 8 + 8;
        V[1].a[0] = (*(short *)((char *)rows[y] + x8) + tx[k] + EF(int, 512)) << 16;
        V[1].a[1] = (*(short *)((char *)rows[y] + x * 8 + 0xa) + ty[k] + EF(int, 516)) << 16;
        V[1].a[4] = *(int *)((char *)rows[y] + x * 8 + 0xc);
        V[2].a[0] = (*(short *)((char *)rows[y + 1] + x * 8) + tx[k] + EF(int, 512)) << 16;
        V[2].a[1] = (*(short *)((char *)rows[y + 1] + x * 8 + 2) + ty[k] + EF(int, 516)) << 16;
        V[2].a[4] = *(int *)((char *)rows[y + 1] + x * 8 + 4);
        V[3].a[0] = (*(short *)((char *)rows[y + 1] + x8) + tx[k] + EF(int, 512)) << 16;
        V[3].a[1] = (*(short *)((char *)rows[y + 1] + x * 8 + 0xa) + ty[k] + EF(int, 516)) << 16;
        V[3].a[4] = *(int *)((char *)rows[y + 1] + x * 8 + 0xc);
        V[0].a[2] = V[2].a[2] = t[0] << 16;
        V[1].a[3] = V[0].a[3] = t[1] << 16;
        V[3].a[2] = V[1].a[2] = ((t[2] + t[0]) << 16) - 0x10000;
        V[3].a[3] = V[2].a[3] = ((t[3] + t[1]) << 16) - 0x10000;
        tri_draw_textured_lit(h, &V[0], &V[1], &V[2], EF(TexT, 656));
        tri_draw_textured_lit(h, &V[3], &V[2], &V[1], EF(TexT, 656));
    }
    int i0, i1, i2, i3;
    if (g_5aec3c == 0) { i0 = 2; i1 = 0; i2 = 1; i3 = 3; }
    else if (g_5aec3c == 2) { i0 = 3; i1 = 2; i2 = 0; i3 = 1; }
    else if (g_5aec3c == 4) { i0 = 1; i1 = 3; i2 = 2; i3 = 0; }
    else if (g_5aec3c == 6) { i0 = 0; i1 = 1; i2 = 3; i3 = 2; }
    else { i0 = i1 = i2 = i3 = x; }
    Rect4 r;
    r.a = (V[i0].a[0] >> 16) - EF(int, 436);
    r.c = (V[i2].a[0] >> 16) - EF(int, 436);
    r.b = (V[i1].a[1] >> 16) - EF(int, 440);
    r.d = (V[i3].a[1] >> 16) - EF(int, 440);
    if (r.d >= 0x180) r.d = 0x17f;
    ((Sn512 &)g_584ae8).f500650(r);
    g_5a7a14.dirty_region_add_rect(r);
    ((Sn512 &)g_584ae8).display_unlock_render_buffer(h);
    *(volatile int *)&x;
}
