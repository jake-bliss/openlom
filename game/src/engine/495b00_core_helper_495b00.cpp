#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) void *__stdcall GetDC(void *);
extern "C" __declspec(dllimport) int __stdcall ReleaseDC(void *, void *);
extern "C" __declspec(dllimport) unsigned __stdcall GetSystemPaletteEntries(void *, unsigned, unsigned, S12PalEnt *);
extern char g_55c698[];
int __cdecl ddraw_check_result(int hr, const char *s) __asm__("__Z18ddraw_check_resulti");
#ifdef __LP64__
void *g_s12_pal;
#define S12PAL_SLOT (&g_s12_pal)
#else
#define S12PAL_SLOT ((void **)((char *)this + 0x698))
#endif
#ifdef __LP64__
#define S12TAB(s) (*(char **)((char *)(s) + 16))
#else
#define S12TAB(s) ((s)->tab)
#endif
#define PAL1 ((S12PalEnt *)((char *)this + 0x280))
#define PAL2 ((S12PalEnt *)((char *)this + 0x658))
int S12Core::go(S12Src *src)
{
    int r, g, b;
    void *hwnd = PF(this, void *, 832);
    void *dc = GetDC(hwnd);
    GetSystemPaletteEntries(dc, 0, 10, ((S12PalEnt *)((char *)this + (860))));
    GetSystemPaletteEntries(dc, 0xf6, 10, ((S12PalEnt *)((char *)this + (1844))));
    ReleaseDC(PF(this, void *, 832), dc);
    int i;
    for (i = 0; i < 10; i++) {
        ((S12PalEnt *)((char *)this + (860)))[i].flags = 0x40;
        ((S12PalEnt *)((char *)this + (1844)))[i].flags = 0x40;
    }
    unsigned char *q = (unsigned char *)this + (901);
    int j;
    for (j = 0x14; j < 0x1ec; q += 4) {
        pixel16_to_rgb(&r, &g, &b, *(unsigned short *)((*(char **)((char *)(src) + (32))) + j));
        j += 2;
        q[-1] = (unsigned char)r;
        q[0] = (unsigned char)g;
        q[1] = (unsigned char)b;
        q[2] = 0x40;
    }
    return ddraw_check_result(PF(this, S12Dd *, 1888)->CreatePalette(4, ((S12PalEnt *)((char *)this + (860))), (&g_s12_pal), 0), g_55c698) != 0;
}
