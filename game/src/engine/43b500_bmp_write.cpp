extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
extern "C" void *f539610(const char *, const char *);
extern "C" int f539660(const void *, int, int, void *);
extern "C" int f5394d0(void *);
extern char str_mode_wb[];
#pragma pack(push, 1)
struct E1BmpHd {
    unsigned short m;
    int size;
    short r1, r2;
    int off;
};
#pragma pack(pop)
struct E1BmpInfo {
    int sz, w, h;
    short planes, bpp;
    int comp, a, b, c, d, e;
};
struct E1BmpBuf {
    E1BmpInfo hdr;
    unsigned char pal[1024];
};
struct E1Ln {
    char c;
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(LOM_SZ32(n), eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct E1BmpSrc {
    unsigned short *pix;
    int w; char lom_gap_0[4]; int  h; char lom_gap_1[4]; int  pitch;
    unsigned short *pal;
    unsigned flags;
    int bmp_write(const char *name);
};
int E1BmpSrc::bmp_write(const char *name)
{
    void *fp;
    unsigned short *q;
    unsigned datasz;
    int rowb;
    E1Ln *line;
    int y;
    struct Fr {
        int r; int  b; int  g;
        int gap[4];
        E1BmpHd hd;
        char pad[2];
        E1BmpInfo info;
        E1BmpBuf buf;
    } f;
    int &r = f.r, &g = f.g, &b = f.b;
    E1BmpHd &hd = f.hd;
    E1BmpInfo &info = f.info;
    E1BmpBuf &buf = f.buf;

    fp = f539610(name, str_mode_wb);
    if (!fp)
        return 0;
    hd.m = 0x4d42;
    if (flags & 4) {
        q = 0;
        int t = w * 0x18 + 0x1f;
        rowb = (t / 32) * 4;
        datasz = rowb * h;
    } else {
        datasz = pitch * h;
        q = (unsigned short *)0x400;
    }
    info.h = lom_cld(8, &(h));
    info.d = (flags >> 2 & 1) << 8;
    info.bpp = (short)(((flags >> 2) & 1) << 4 | 8);
    info.comp = 0;
    info.a = 0;
    info.b = 0;
    info.c = 0;
    info.e = 0;
    info.sz = 0x28;
    info.w = lom_cld(8, &(w));
    info.planes = 1;
    buf.hdr = info;
    if (flags & 2) {
        for (int i = 0; i < 0x200; i += 2) {
            ((ResMgr *)&g_584ae8)->pixel16_to_rgb(&r, &g, &b, *(unsigned short *)((char *)pal + i));
            buf.pal[i * 2 + 2] = (unsigned char)r;
            buf.pal[i * 2 + 1] = (unsigned char)g;
            buf.pal[i * 2] = (unsigned char)b;
        }
    }
    hd.size = (int)q + datasz + 0xe;
    hd.off = (int)q + 0xe;
    hd.r1 = 0;
    hd.r2 = 0;
    f539660(&hd, 0xe, 1, fp);
    f539660(&buf, buf.hdr.sz + (int)q, 1, fp);
    if (flags & 4) {
        q = pix + (pitch >> 1) * (h - 1);
        line = new E1Ln[rowb];
        for (y = 0; y < h; y++) {
            char *o = (char *)line;
            unsigned short *s = q;
            for (int x = 0; x < w; x++) {
                    ((ResMgr *)&g_584ae8)->pixel16_to_rgb(&r, &g, &b, *s);
                *o++ = (char)g;
                *o++ = (char)r;
                *o++ = (char)b;
                s++;
            }
            q -= pitch >> 1;
            f539660((char *)line, rowb, 1, fp);
        }
        if (line)
            delete[] line;
    } else {
        f539660(pix, datasz, 1, fp);
    }
    f5394d0(fp);
    return 1;
}
