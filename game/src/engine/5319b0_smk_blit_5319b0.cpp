#include "../../include/lom/unit.h"
#include "../../include/lom/game/video/events_video.h"
struct D2Sc {
    virtual int __stdcall m0() = 0;
    virtual int __stdcall m1() = 0;
    virtual int __stdcall m2() = 0;
    virtual int __stdcall m3() = 0;
    virtual int __stdcall m4() = 0;
    virtual int __stdcall m5() = 0;
    virtual int __stdcall m6() = 0;
    virtual int __stdcall m7() = 0;
    virtual int __stdcall m8() = 0;
    virtual int __stdcall m9() = 0;
    virtual int __stdcall m10() = 0;
    virtual int __stdcall m11() = 0;
    virtual int __stdcall m12() = 0;
    virtual int __stdcall m13() = 0;
    virtual int __stdcall m14() = 0;
    virtual int __stdcall m15() = 0;
    virtual int __stdcall m16() = 0;
    virtual int __stdcall m17() = 0;
    virtual int __stdcall m18() = 0;
    virtual int __stdcall m19() = 0;
    virtual int __stdcall m20() = 0;
    virtual int __stdcall m21() = 0;
    virtual int __stdcall m22() = 0;
    virtual int __stdcall m23() = 0;
    virtual int __stdcall m24() = 0;
    virtual int __stdcall m25(int, int *, int, int) = 0;
    virtual int __stdcall m26() = 0;
    virtual int __stdcall m27() = 0;
    virtual int __stdcall m28() = 0;
    virtual int __stdcall m29() = 0;
    virtual int __stdcall m30() = 0;
    virtual int __stdcall m31() = 0;
#ifdef __LP64__
    virtual int __stdcall m32(void *) = 0;
#else
    virtual int __stdcall m32(int) = 0;
#endif
};
struct D2Sm {
    int rect[9];
    int surf;
    int pad[17];
};
extern D2Sc *win_primary_surface[];
extern D2Sm win_surface_descs[];
struct D2Sq {
    int *h;
    int f04;
    unsigned char *buf;
    unsigned short pal[256];
    void smk_blit(int mode, int x, int y);
};
void D2Sq::smk_blit(int mode, int x, int y)
{
    unsigned char *p = buf;
    win_primary_surface[mode]->m25(0, win_surface_descs[mode].rect, 1, 0);
#ifdef __LP64__
    void *s;
    __builtin_memcpy(&s, win_surface_descs[mode].pad, sizeof s);
#else
    int s = win_surface_descs[mode].surf;
#endif
    int w = (LOM_UNSHIFTED("src/eng/5319b0_smk_blit_5319b0.cpp:65: []: object of unknown layout"), h[1]);
    int skip = 0x280 - w;
    unsigned short *d = (unsigned short *)s + (y * 0x280 + x);
    int r;
    for (r = 0; r < (LOM_UNSHIFTED("src/eng/5319b0_smk_blit_5319b0.cpp:69: []: object of unknown layout"), h[2]); r++) {
        int c;
        for (c = 0; c < w; ) {
            *d++ = pal[*p++];
            c++;
            w = (LOM_UNSHIFTED("src/eng/5319b0_smk_blit_5319b0.cpp:74: []: object of unknown layout"), h[1]);
        }
        d += skip;
    }
    win_primary_surface[mode]->m32(s);
}
