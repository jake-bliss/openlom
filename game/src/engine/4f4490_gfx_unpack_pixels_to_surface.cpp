#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/surfaces.h"
#include "../../include/lom/types/c_d4bm.h"
#include "../../include/lom/lp64.h"
struct D4Dd { int dwSize, dwFlags, dwHeight, dwWidth, lPitch; char pad[0x24 - 0x14]; unsigned char *lpSurface; char rest[0x6c - 0x28]; };
extern D4Bm *g_584aa8;
extern D4Bm g_573288;
extern unsigned char g_573298[];
static D4Bm *d4_bm() { D4Bm *p = g_584aa8; if (p == 0) p = &g_573288; return p; }
#define D4BM d4_bm()
int __cdecl gfx_unpack_pixels_to_surface(unsigned char *src, void *surf, int w, int h, unsigned char *lut, int flip)
{
    D4Dd d;
    if (lut == 0) lut = g_573298;
    memset(&d, 0, sizeof d);
    d.dwSize = 0x6c;
    ((int (__stdcall *)(void *, void *, void *, int, int))LOM_VTB(surf, 0x64))(surf, 0, &d, 1, 0);
    unsigned i = 0;
    if (flip == 0) {
        unsigned char *dst = d.lpSurface;
        for (int y = h; y != 0; y--) {
            for (int x = w; x != 0; x--) {
                *dst++ = lut[(*src >> ((((unsigned char)i & (unsigned char)D4BM->s1) * (char)D4BM->s2) & 0x1f)) & D4BM->mask & 0xff];
                src += ((i & D4BM->s1) == D4BM->s1);
                i++;
            }
            dst += d.lPitch - w;
        }
    } else {
        unsigned char *dst = d.lpSurface + w - 1;
        for (int y = h; y != 0; y--) {
            for (int x = w; x != 0; x--) {
                *dst-- = lut[(*src >> ((((unsigned char)i & (unsigned char)D4BM->s1) * (char)D4BM->s2) & 0x1f)) & D4BM->mask & 0xff];
                src += ((i & D4BM->s1) == D4BM->s1);
                i++;
            }
            dst += d.lPitch + w;
        }
    }
    ((int (__stdcall *)(void *, int))LOM_VTB(surf, 0x80))(surf, 0);
    return 0;
}
