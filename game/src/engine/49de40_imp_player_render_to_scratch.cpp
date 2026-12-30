#include "../../include/lom/unit.h"
extern int surface_memory_bytes;
extern int g_58364c;
#if 0
extern long lom_583708;
#define g_583708 lom_583708
#else
extern int g_583708;
#endif
extern unsigned char g_5836cc;
extern "C" int __cdecl atexit(void (__cdecl *)(void)) __asm__("__Z6atexitv");
void __cdecl ui_counter_dec_49e060();
struct __attribute__((aligned(8))) Bmp {
#if 0
    long data;
    int f04;
    int h;
    int f0c;
    int f10;
    int f14;
    char lom_p1c[4];
    long f18, f1c;
#else
    int data;
    char lom_gap_0[4]; int f04;
    char lom_gap_1[4]; int h;
    char lom_gap_2[4]; int f0c;
    char lom_gap_3[4]; int f10;
    char lom_gap_4[4]; int f14; char lom_gap_5[4]; int  f18; char lom_gap_6[4]; int  f1c;
#endif
    Bmp(void *src, void *pal, void *frame) __asm__("__ZN4G6PlC1EP5G6DdsP4G6O2P4G6O3");
    ~Bmp() { surface_memory_bytes -= 0x20; surface_free(); }
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
};
struct Rect5 {
    Bmp *bmp;
    int x, y, w, h;
    Rect5(Bmp *b, int ax, int ay, int aw, int ah) { g_58364c += 0x14; bmp = b; x = ax; y = ay; w = aw; h = ah; }
    ~Rect5() { g_58364c -= 0x14; }
};
struct Rect5Raw {
    void *bmp;
    int x, y, w, h;
    Rect5Raw(void *a, int b, int c, int d, int e) { bmp = a; x = b; y = c; w = d; h = e; }
};
struct Surf {
#ifdef __LP64__
    long data;
#else
    int data;
#endif
    int f04;
    char lom_gap_0[4]; int h;
#ifdef __LP64__
                    
#endif
    int surface_allocate(int w, int h, int z) __asm__("__ZN4G6Pl16surface_allocateEiii");
    void f495db0(Rect5 *src, int x, int y) __asm__("__ZN5E2Pl37pl_blitEP4E2Spii");
};
extern Surf g_5836f8;
#if 0
extern char lom_pl_5836f8[];
#define g_5836f8 (*(Surf *)lom_pl_5836f8)
#endif
extern Rect5 g_5836e0;
#if 0
extern char lom_rect_5836e0[];
#define g_5836e0 (*(Rect5 *)lom_rect_5836e0)
#endif
struct Frame {
    unsigned short f0, w, h;
};
struct __attribute__((aligned(8))) Pal {
#if 0
    char p00[0x128];
    long tab;
#else
    char p00[0x11c];
    char lom_gap_0[20]; int tab;
#endif
};
struct Imp {
#if 0
    char p00[0x20];
    Frame *frame;
    char p28[0x58 - 0x28];
    Pal *pal;
#else
    char p00[0x1c];
    char lom_gap_0[28]; Frame *frame;
    char p20[0x3c - 0x20];
    char lom_gap_1[28]; Pal *pal;
#endif
    int *imp_player_render_to_scratch();
    void *imp_player_get_surface() __asm__("__ZN4G6Sw22imp_player_get_surfaceEv");
};
int *Imp::imp_player_render_to_scratch()
{
    if (!(g_5836cc & 2)) {
        g_5836cc |= 2;
        g_58364c += 0x14;
        g_5836e0.bmp = 0;
        g_5836e0.h = 0;
        g_5836e0.w = 0;
        g_5836e0.y = 0;
        g_5836e0.x = 0;
        atexit(ui_counter_dec_49e060);
    }
    if (frame == 0)
        return 0;
    if (g_5836f8.f04 < frame->w || g_5836f8.h < frame->h) {
        g_5836f8.surface_allocate(frame->w, frame->h, 0);
        if (lom_cld(8, &(g_5836f8.data)) == 0)
            return 0;
    }
    g_583708 = lom_cld(8, &(pal->tab));
    void *src = imp_player_get_surface();
    if (src == 0)
        return 0;
    Bmp bm(src, pal, frame);
    if (lom_cld(8, &(bm.data)) == 0)
        return 0;
    Rect5 r(&bm, 0, 0, frame->w, frame->h);
    g_5836f8.f495db0(&r, 0, 0);
    *(Rect5Raw *)&g_5836e0 = Rect5Raw(&g_5836f8, 0, 0, frame->w, frame->h);
    return (int *)&g_5836e0;
}
