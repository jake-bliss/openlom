#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap13.h"

#ifdef __LP64__
#define LockH void *
#else
#define LockH int
#endif
#ifdef __LP64__
#define TexT long
#define TEXOFF(x) ((long)(int)(x))
#else
#define TexT int
#define TEXOFF(x) (x)
#endif
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static int lom_vt_calls, lom_vt_vis, lom_vt_rc, lom_vt_lit, lom_vt_on = -1;
#endif
struct E4Rq {
    int a, b, c, d;
};
struct E4Cl {
    short x, y;
    int u;
};
struct E4Tv {
    int x, y, tx, ty, u;
};
struct E4Tr {
    int x, y, w, h;
};
struct E4Ce {
    short idx;
    short pad[3];
};
struct E4Sg {
    LockH display_lock_render_buffer() __asm__("__ZN6G4CGfx26display_lock_render_bufferEv");
    void display_unlock_render_buffer(LockH p) __asm__("__ZN6G4CGfx28display_unlock_render_bufferEPi");
};
struct E4Vv {
    char p000[0x1d8];
    char lom_gap_0[4]; int f1d8;
    char p1dc[0x1e4 - 0x1dc];
    int f1e4; int  f1e8;
    char p1ec[0x1fc - 0x1ec];
    int f1fc; int  f200;
    char p204[4];
    int f208;
    char p20c[0x220 - 0x20c];
#ifdef __LP64__
    int (*f220)(void *, int, int, E4Rq);
#else
    int (E4Vv::*f220)(int, int, E4Rq);
#endif
    char p224[0x22c - 0x224];
    int f22c[9];
    int f250[9];
    char p274[0x284 - 0x274];
    TexT f284;
    char p288[0x202ac - 0x288];
    char lom_gap_1[28]; E4Cl **f202ac;
    char p202b0[0x202c0 - 0x202b0];
    int f202c0; int  f202c4;
    void tri_draw_textured_lit(LockH s, E4Tv *a, E4Tv *b, E4Tv *c, TexT z) __asm__("__ZN5Sc51221tri_draw_textured_litEPvP5Vx512S2_S2_l");
    int map_view_draw_tiles(E4Rq r1, E4Rq r2, int z);
};
#ifdef __LP64__
#define VIEW_FN(x, y, r) f220(this, x, y, r)
#else
#define VIEW_FN(x, y, r) (this->*f220)(x, y, r)
#endif
extern E4Sg g_584ae8;
extern E4Tr *g_5aeb84;
extern int g_5aeb88;
extern E4Ce *map_cells;
int E4Vv::map_view_draw_tiles(E4Rq r1, E4Rq r2, int z)
{
    int col;
    LockH s;
    int n;
    E4Tv t[4];
    int row;
    if (f284 == 0)
        return 0;
    s = g_584ae8.display_lock_render_buffer();
    if (s == 0)
        return 0;
    r1.a -= f1fc;
    r1.c -= f1fc;
    r1.b -= f200;
    r1.d -= f200;
    if (f1d8 != 0) {
        r2.a -= f1fc;
        r2.c -= f1fc;
        r2.b -= f200;
        r2.d -= f200;
    }
    n = 0;
    if (z == 0) {
        f1e4 = 0;
        f1e8 = 0;
    }
    col = f1e4;
    for (row = f1e8; row < f202c4; row++, f1e4 = 0) {
        for (col = f1e4; col < f202c0; col++) {
            int k, k2, idx;
            E4Tr *rc;
            if (f1d8 != 0) {
                k = VIEW_FN(col, row, r1);
                k2 = VIEW_FN(col, row, r2);
                if (k == -1 && k2 == -1)
                    goto next;
                if (k == -1)
                    k = k2;
            } else {
                k = VIEW_FN(col, row, r1);
                if (k == -1)
                    goto next;
            }
            idx = map_cells[row * f202c0 + col].idx;
            if (idx < 0 || idx >= g_5aeb88)
                rc = 0;
            else
                rc = (E4Tr *)((char *)g_5aeb84 + idx * 16);
#ifdef __LP64__
            lom_vt_vis++;
            if (rc != 0) lom_vt_rc++;
            if (rc != 0 && (f202ac[row][col].u | f202ac[row][col + 1].u | f202ac[row + 1][col].u | f202ac[row + 1][col + 1].u) != 0) lom_vt_lit++;
#endif
            if (rc != 0) {
                t[0].x = (f202ac[row][col].x + f22c[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 556 + lom_ix(k) * 4) - 568) / 4)] + f1fc) << 16;
                t[0].y = (f202ac[row][col].y + f250[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 592 + lom_ix(k) * 4) - 604) / 4)] + f200) << 16;
                t[0].u = f202ac[row][col].u;
                t[1].x = (f202ac[row][col + 1].x + f22c[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 556 + lom_ix(k) * 4) - 568) / 4)] + f1fc) << 16;
                t[1].y = (f202ac[row][col + 1].y + f250[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 592 + lom_ix(k) * 4) - 604) / 4)] + f200) << 16;
                t[1].u = f202ac[row][col + 1].u;
                t[2].x = (f202ac[row + 1][col].x + f22c[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 556 + lom_ix(k) * 4) - 568) / 4)] + f1fc) << 16;
                t[2].y = (f202ac[row + 1][col].y + f250[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 592 + lom_ix(k) * 4) - 604) / 4)] + f200) << 16;
                t[2].u = f202ac[row + 1][col].u;
                t[3].x = (f202ac[row + 1][col + 1].x + f22c[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 556 + lom_ix(k) * 4) - 568) / 4)] + f1fc) << 16;
                t[3].y = (f202ac[row + 1][col + 1].y + f250[((lom_cm(lom_offmap13_v, lom_offmap13_s, 13, 592 + lom_ix(k) * 4) - 604) / 4)] + f200) << 16;
                t[3].u = f202ac[row + 1][col + 1].u;
                t[0].tx = t[2].tx = rc->x << 16;
                t[0].ty = t[1].ty = rc->y << 16;
                t[1].tx = t[3].tx = ((rc->w + rc->x) << 16) - 0x10000;
                t[2].ty = t[3].ty = ((rc->h + rc->y) << 16) - 0x10000;
                tri_draw_textured_lit(s, &t[0], &t[1], &t[2], f284);
                tri_draw_textured_lit(s, &t[3], &t[2], &t[1], f284);
            }
            if (z != 0) {
                n++;
                if (n >= f208) {
                    f1e4 = col + 1;
                    f1e8 = row;
                    if (col + 1 >= f202c0) {
                        f1e4 = 0;
                        f1e8 = row + 1;
                    }
                    g_584ae8.display_unlock_render_buffer(s);
                    return 1;
                }
            }
        next:;
        }
    }
#ifdef __LP64__
    if (lom_vt_on < 0) lom_vt_on = getenv("LOM_TRACE_LOC") != 0;
    if (lom_vt_on && ++lom_vt_calls % 60 == 1) lom_log(1, "trace_vt call=%d cols=%d rows=%d passed_f220=%d rc_nonnull=%d lit_quads=%d f1fc=%d f200=%d", lom_vt_calls, f202c0, f202c4, lom_vt_vis, lom_vt_rc, lom_vt_lit, f1fc, f200);
    if (lom_vt_on && lom_vt_calls % 60 == 1) {
        long *sl = (long *)s;
        unsigned short *px = (unsigned short *)sl[0];
        int nz = 0, nzm = 0, rr, cc;
        for (rr = 0; rr < 504; rr++)
            for (cc = 0; cc < 760; cc++) {
                if (px[rr * 760 + cc] != 0) nz++;
                if (rr >= 100 && rr < 400 && cc >= 100 && cc < 650 && px[rr * 760 + cc] != 0) nzm++;
            }
        lom_log(1, "trace_vt2 nz=%d nz_mid=%d px=%p L0=%lx L1=%lx L2=%lx L3=%lx L4=%lx L5=%lx L6=%lx cl=%d,%d,%d,%d tex=%lx", nz, nzm, (void *)px, sl[0], sl[1], sl[2], sl[3], sl[4], sl[5], sl[6], *(int *)((char *)this + (640)), *(int *)((char *)this + (644)), *(int *)((char *)this + (648)), *(int *)((char *)this + (652)), (long)f284);
    }
    lom_vt_vis = lom_vt_rc = lom_vt_lit = 0;
#endif
    f1e4 = col;
    f1e8 = row;
    g_584ae8.display_unlock_render_buffer(s);
    return 1;
}
