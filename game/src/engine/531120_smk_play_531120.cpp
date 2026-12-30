#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct D2Sm {
    char p00[4];
    int w;
    int ht;
    int frames;
    char p10[0x374 - 0x10];
    int cur;
};
struct D2Mg {
    int hwnd;
    int message;
    int wp;
    int lp;
    int time;
    int px;
    int py;
};
struct D2Ra4 : ResMgr {
    char *f4fe670(char *name) __asm__("__ZN5G10Pu21file_find_local_or_cdEPc");
};
#ifdef __LP64__
#define SmkOpenRet D2Sm *
#define SmkBuf void *
#else
#define SmkOpenRet int
#define SmkBuf int
#endif
extern "C" __declspec(dllimport) SmkOpenRet __stdcall h54d370(char *name, int flags, int n);
extern "C" __declspec(dllimport) int __stdcall h54d36c(D2Sm *h, int on);
extern "C" __declspec(dllimport) int __stdcall h54d368(D2Sm *h, int a, int b, int c, int d, SmkBuf buf, int e);
extern "C" __declspec(dllimport) int __stdcall h54d360(D2Sm *h);
extern "C" __declspec(dllimport) int __stdcall h54d358(D2Sm *h);
extern "C" __declspec(dllimport) int __stdcall h54d354(D2Sm *h);
extern "C" __declspec(dllimport) int __stdcall h54d284(D2Mg *m, int hwnd, int lo, int hi, int rm);
extern void *__cdecl f53c1f0(int n);
struct D2Sp {
    D2Sm *h;
    int f4;
    void *buf;
    char p0c[0x20c - 0xc];
    int f20c;
    int f210;
    int f214;
    int f218;
    int f21c;
    int f220;
    int f224;
    void f531030() __asm__("__ZN4D2Sk9smk_closeEv");
    void f530f00() __asm__("__ZN4D2Sh9smk_frameEv");
    void f531930() __asm__("__ZN4D2Sq7smk_palEv");
    int smk_play(char *name, int mode);
};
extern D2Sp smk_player;
int D2Sp::smk_play(char *name, int mode)
{
    D2Mg m;
    D2Sm *s;
    if (f4 != 0)
        f531030();
    if (f224 == 0)
        ((D2Ra4 *)&g_584ae8)->display_create_offscreen_surface(4, 0x280, 0x1e0, 0x10);
    char *path = ((D2Ra4 *)&g_584ae8)->f4fe670(name);
    h = (D2Sm *)h54d370(path, 0xfe000, -1);
    if (h == 0)
        return 0;
    f531930();
    buf = f53c1f0(h->w * h->ht);
    s = h;
    f210 = f220;
    f20c = f21c;
    f218 = s->ht + f220;
    f214 = s->w + f21c;
    h54d36c(s, 1);
    s = h;
    f4 = 1;
    h54d368(s, 0, 0, s->w, s->ht, (SmkBuf)buf, 0);
    h54d360(h);
    h54d358(h);
    if (mode == 1) {
        while (f4 != 0) {
            int i;
            smk_player.f530f00();
            i = h54d354(smk_player.h);
            while (i != 0)
                i = h54d354(smk_player.h);
            if (smk_player.h->cur == smk_player.h->frames - 1)
                smk_player.f531030();
            h54d284(&m, 0, 0x100, 0x108, 1);
            if (m.message == 0x100)
                smk_player.f531030();
            h54d284(&m, 0, 0x200, 0x209, 1);
            if (m.message == 0x202)
                smk_player.f531030();
            if (m.message == 0x205)
                smk_player.f531030();
        }
    }
    return 1;
}
