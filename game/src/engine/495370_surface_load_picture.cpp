#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/lp64.h"
int __cdecl f4a2810(char *data, int size, int *w, int *h) __asm__("__Z13lbm_read_sizePjiPiS0_");
int __cdecl f4a28f0(char *data, int size, lom_iptr dst, int n) __asm__("__Z15lbm_unpack_bodyPhjS_j");
int __cdecl f4a2ae0(char *data, int size, unsigned char *pal) __asm__("__Z19lbm_extract_palettePKhiPh");
extern "C" char *strcpy(char *, const char *);
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
static __attribute__((noinline)) unsigned char lom_tb(const void *b, unsigned long i) { return *(const unsigned char *)((unsigned long)b + i); }
static void lom_tr(const char *tag, const char *data, int size, int a, int b, int c)
{
    if (!getenv("LOM_TRACE_LOC"))
        return;
    char h[200];
    int k = 0;
    for (int i = 0; i < 0x30 && data && size > i && k < 190; i++) {
        unsigned char v = lom_tb(data, i);
        h[k++] = "0123456789abcdef"[v >> 4];
        h[k++] = "0123456789abcdef"[v & 15];
        if ((i & 3) == 3)
            h[k++] = ' ';
    }
    h[k] = 0;
    lom_log(1, "trace_lbm %s data=%p size=%d a=%d b=%d c=%d %s", tag, (const void *)data, size, a, b, c, h);
}
#define LOM_TR(tag, a, b, c) lom_tr(tag, data, size, a, b, c)
#else
#define LOM_TR(tag, a, b, c) do {} while (0)
#endif
struct D4Pl : G6Pl {
    int surface_load_picture(const char *path);
};
int D4Pl::surface_load_picture(const char *path)
{
    int h_, w_;
    char buf[0x4000];
    unsigned char pal[0x300];
    G9Fr fr(path, 0, buf, 0x4000, 1);
    char *data = fr.data;
    int size = fr.size;
    LOM_TR("open", fr.state, 0, 0);
    if (data == 0)
        return 0;
    {
        int hr = f4a2810(data, size, &w_, &h_);
        LOM_TR("hdr", hr, w_, h_);
        if (hr == 0)
            return 0;
        int pr = surface_allocate(w_, h_, 0);
        LOM_TR("plane", pr, w_, h_);
        if (pr == 0)
            return 0;
    }
    int ur = f4a28f0(data, size, a0, h * pitch);
    LOM_TR("rle", ur, h, pitch);
    if (ur == 0) {
        surface_free();
        return 0;
    }
    f4a2ae0(data, size, pal);
    LOM_TR("pal", pal[3], pal[4], pal[5]);
    for (int i = 0; i < 0x300; i++)
        pal[i] <<= 2;
    LOM_X10SET(*this, LOM_P2I(((G6Gs *)&g_584ae8)->gfx_find_or_add_palette(pal, (void *)path)));
    int n = strlen(path);
    if (z1c != 0) {
        surface_memory_bytes -= strlen(z1c);
        if (z1c != 0)
            eng_dbg_free(z1c, eng_dbg_file, 0x3f6, 0);
    }
    z1c = (char *)eng_dbg_alloc(n + 1, eng_dbg_file, 0x3fa, 0);
    if (z1c != 0)
        strcpy(z1c, path);
    surface_memory_bytes += n + 1;
    return 1;
}
