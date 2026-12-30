#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
#include "../../include/lom/types/c_g11l.h"
#include "../../include/lom/types/sound_manager.h"
extern "C" __declspec(dllimport) void *__stdcall GetDC(void *h);
extern "C" __declspec(dllimport) int __stdcall TextOutA(void *dc, int x, int y, const char *s, int n);
extern int __cdecl f53a090(char *buf, const char *fmt, ...);
struct D3Rc47af50 {
    int a, b, c, d;
};
inline D3Rc47af50 mk(int a, int b, int c, int d)
{
    D3Rc47af50 r;
    r.a = a;
    r.b = b;
    r.c = c;
    r.d = d;
    return r;
}
struct D3Cam47af50 {
    char p0[0x1ec];
    char lom_gap_0[4]; int f1ec;
    int f1f0;
    char p1f4[0x1fc - 0x1f4];
    int f1fc;
    int f200;
    char p204[0x220 - 0x204];
#ifdef __LP64__
    int (*fp)(void *, int, int, D3Rc47af50);
#else
    int (D3Cam47af50::*fp)(int x, int y, D3Rc47af50 r);
#endif
};
struct __attribute__((aligned(8))) D3Wld47af50 : Map {
    int f4a5240(int x, int y) __asm__("__ZN3Map8get_tileEii");
    void map_update_terrain_ambience();
};
extern D3Cam47af50 g_5876d0;
#ifdef __LP64__
#define VIEW_HIT(x, y, r) g_5876d0.fp(&g_5876d0, x, y, r)
#else
#define VIEW_HIT(x, y, r) (g_5876d0.*g_5876d0.fp)(x, y, r)
#endif
extern void *g_584d54;
extern int g_586798;
extern int g_5863b4;
extern char shared_string_buffer[];
extern SoundManager g_585408;
void D3Wld47af50::map_update_terrain_ambience()
{
    struct Fr {
        int pri[9];
        int cnt[9];
        int z[9];
    } fr;
    int *pri = fr.pri;
    int *cnt = fr.cnt;
    int *z = fr.z;
    int n;
    int *zp = cnt;
    for (n = 9; n != 0; n--) {
        *zp = 0;
        zp++;
    }
    int *zq = z;
    for (n = 9; n != 0; n--) {
        *zq = 0;
        zq++;
    }
    int y = 0;
    int cx = g_5876d0.f1ec;
    int cy = g_5876d0.f1f0;
    int c = (cx * 2 + 0x27f) - g_5876d0.f1fc;
    int b = -g_5876d0.f200;
    int d = (cy * 2 + 0x17f) - g_5876d0.f200;
    int a = -g_5876d0.f1fc;
    volatile int sel = 0;
    pri[0] = 100000;
    pri[1] = 2;
    pri[2] = 7;
    pri[3] = 6;
    pri[4] = 5;
    pri[5] = 4;
    pri[6] = 8;
    pri[7] = 3;
    pri[8] = 1;
    if (0 < ch) {
        do {
            int x = 0;
            if (0 < cw) {
                do {
                    if (VIEW_HIT(x, y, mk(a, b, c, d)) != -1) {
                        int k = tiledefs.lookup(f4a5240(x, y));
                        if (k < 0 || 8 < k)
                            k = 0;
                        cnt[k] = cnt[k] + 1;
                    }
                    x++;
                } while (x < cw);
            }
            y++;
        } while (y < ch);
    }
    int best = 0;
    int bi = 0;
    int i = 0;
    int *p = cnt;
    do {
        if (best < *p) {
            bi = i;
            best = *p;
        }
        i++;
        p++;
    } while (i < 9);
    int j = 0;
    int off = bi * 4;
    do {
        if (cnt[j] == best && pri[j] < *(int *)((char *)pri + off)) {
            off = j * 4;
            bi = j;
        }
        j++;
    } while (j < 9);
    if (g_586798 != 0) {
        const char *s;
        switch (bi) {
        case 0: s = "illegal"; break;
        case 1: s = "water"; break;
        case 2: s = "desert"; break;
        case 3: s = "mountain"; break;
        case 4: s = "happy"; break;
        case 5: s = "ice"; break;
        case 6: s = "plains"; break;
        case 7: s = "swamp"; break;
        case 8: s = "lava"; break;
        default: goto draw;
        }
        f53a090(shared_string_buffer, s);
    draw:
        void *dc = GetDC(g_584d54);
        TextOutA(dc, 10, 0x15e, shared_string_buffer, strlen(shared_string_buffer));
    }
    if (bi != g_5863b4) {
        g_585408.sound_set_terrain_ambience(bi);
        g_5863b4 = bi;
    }
}
