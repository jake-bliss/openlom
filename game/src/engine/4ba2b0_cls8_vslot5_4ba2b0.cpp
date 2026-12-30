#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/maps/offmap16146.h"

#ifdef __LP64__
#define SurfArg void *
#else
#define SurfArg int
#endif
extern int g_583650;
extern int surface_memory_bytes;
extern int current_player;
extern int local_player_record_index;
extern int map_entity_table;
extern int g_5ae9c4;
extern int g_5a9de8;
extern SurfArg win_back_surface;
extern char *g_55d600;
extern int g_55d608[];
extern int g_55d628[];
extern char shared_string_buffer[];
struct Q4ba { int a, b, c, d; };
struct Rc4ba {
    int a, b, c, d;
    Rc4ba() { d = 0; c = 0; b = 0; a = 0; }
    ~Rc4ba() { g_583650 -= 0x10; }
};
struct Rf4ba {
#ifdef __LP64__
    long p;
    int a;
    int lom_sp0;
    int b;
    int lom_sp1;
    int c;
    int lom_sp2;
    long d;
    int e;
    int lom_sp3;
    long f, g;
#else
    int p, a, b, c, d, e, f, g;
#endif
    void f4950f0(SurfArg, int) __asm__("__ZN7T4950f016cls8_ctor_4950f0EPvi");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    ~Rf4ba() { surface_memory_bytes -= 0x20; surface_free(); }
};
struct Mp4ba : Map {};
extern Mp4ba g_5ae958;
struct Ov4ba { void cursor_warp(int, int, int) __asm__("__ZN5G4CUi11cursor_warpEiii"); };
extern Ov4ba g_5a9e04;
struct Sn4ba : ResMgrB9 { void f500650(Q4ba) __asm__("__lom_abi_9092bb7100"); };
struct Pn4ba { void f47f230(Rf4ba *, char *, Rc4ba *, int, int, int) __asm__("__ZN6E1Wrap22font_draw_wrapped_textEPvPcPiiii"); };
extern Pn4ba *g_5a9dec;
extern "C" int __cdecl sprintf(char *, char *, ...);
struct __attribute__((aligned(8))) C4ba {
    char p00[0x1c];
    char lom_gap_0[28]; int loc;
    char lom_gap_1[4]; char p20[0x10];
    char lom_gap_2[16]; unsigned fl30;
    char lom_gap_3[4]; unsigned char fl34;
    char p35[0xf];
    char lom_gap_4[16]; int k44;
    char p48[8];
    int k50;
    int k54;
    int f4ba060() __asm__("__ZN1C16cls8_tick_expireEv");
    void f4f5b30(int) __asm__("__ZN6Holder1fEi$51f95caa");
    void f4f6890(int, int, int) __asm__("__ZN4Cls46vslot5Eiii");
    int cls8_vslot5_4ba2b0(int x, int y, int z);
};
#pragma pack(push, 4)
struct Fa4ba {
    int p;
    double ddx;
    double da;
    char lom_gap_0[4]; float v[11];
};
struct Fb4ba {
    int p;
    double ddy;
    double db;
    int q;
};
#pragma pack(pop)
int C4ba::cls8_vslot5_4ba2b0(int x, int y, int z)
{
    Fa4ba fa;
    Fb4ba fb;
    g_583650 += 0x10;
    Rc4ba r;
    if (g_5a7d90[local_player_record_index].f0 != current_player) {
        return 1;
    }
    if (fl30 & 2) {
        return 0;
    }
    if (f4ba060()) {
        return 1;
    }
    if (k44 < 0) {
        return 1;
    }
    if (k44 == 4) {
        fl34 |= 2;
        f4f6890(x, y, 2);
        return 1;
    }
    if (k44 == 2)
        f4f5b30(0);
    if (k44 == 3)
        f4f5b30(1);
    int px = loc % g_5ae9c4;
    int py = loc / g_5ae9c4;
    g_5ae958.fn_4a6600_2(fa.v, px, py);
    int a0 = (int)fa.v[3];
    int b0 = (int)fa.v[4];
    int c0 = (int)fa.v[5];
    g_5ae958.fn_4a6600_2(fa.v, g_55d608[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5625352 + lom_ix(k54) * 4) - 5628252) / 4)] + px, g_55d628[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5625384 + lom_ix(k54) * 4) - 5628284) / 4)] + py);
    int a1 = (int)fa.v[3];
    int b1 = (int)fa.v[4];
    int c1 = (int)fa.v[5];
    int down = c1 > c0;
    int n = k50;
    if (k44 == 2 || k44 == 3)
        n--;
    if (n < 1)
        n = 1;
    int dx = ((a0 - a1) * 256) / n >> 8;
    int dy = ((b0 - b1) * 256) / n >> 8;
    int i, e, s;
    if (!down) {
        i = 0;
        e = n;
        s = 1;
    } else {
        i = n - 1;
        e = -1;
        s = -1;
    }
    if (i != e) {
        fb.ddy = dy;
        fb.db = b1;
        fa.ddx = dx;
        fa.da = a1;
        do {
            fl34 |= 2;
            int yy = (int)(fb.ddy * (i - -0.5) + fb.db) + y - b0;
            int xx = (int)(fa.ddx * (i - -0.5) + fa.da) + x - a0;
            f4f6890(xx, yy, 2);
            i += s;
        } while (i != e);
    }
    if (k44 == 2 || k44 == 3) {
        f4f5b30(k44);
        fl34 |= 2;
        f4f6890(x, y, 2);
        if (map_entity_table == 0) {
            g_5a9e04.cursor_warp(x, y, 1);
            map_entity_table = 1;
        }
        if (g_5a9de8 >= 1) {
            sprintf(shared_string_buffer, g_55d600, g_5a9de8);
            Rf4ba ref;
            ref.f4950f0(win_back_surface, 0);
            if (ref.p) {
                ref.b = 0x180;
                r.a = x;
                r.b = y;
                r.c = 100;
                r.d = 0x14;
                g_5a9dec->f47f230(&ref, shared_string_buffer, &r, 2, -1, 0);
                Q4ba q;
                q.a = r.a;
                q.b = r.b;
                q.c = r.c + r.a;
                q.d = r.d + r.b;
                ((Sn4ba &)g_584ae8).f500650(q);
            }
        }
    }
    return 1;
}
