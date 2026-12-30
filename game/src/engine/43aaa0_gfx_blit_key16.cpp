#include "../../include/lom/unit.h"
#include "../../include/lom/types/surf_rec.h"
#include "../../include/lom/game/net/session.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
typedef SurfRec G2kSurf;
#define G2K_PAL(s) LOM_I2P(unsigned short *, (s)->f10)
#else
struct G2kSurf {
    unsigned char *data;
    int a, b;
    int pitch;
    unsigned short *pal;
};
#define G2K_PAL(s) ((s)->pal)
#endif
struct G2kBlit {
    G2kSurf *s;
    int x, y, w, h;
};
struct G2kPage : SurfRec {
    void gfx_blit_key16(G2kBlit *p, int dx, int dy, unsigned char key);
};
void G2kPage::gfx_blit_key16(G2kBlit *p, int dx, int dy, unsigned char key)
{
    G2kSurf *s = p->s;
    unsigned short *pal = G2K_PAL(s);
    LOM_CNT(13);
    if (pal == 0) {
        LOM_CNT(17);
        OutputDebugStringA("doodad palette in NULL in GPTBLIT8to16\r\n");
        return;
    }
    int w = p->w;
    int pp = f0c >> 1;
    int srcSkip = s->f0c - w;
    int dstSkip = pp - w;
    unsigned char *src = LOM_I2P(unsigned char *, p->y * s->f0c + p->x + LOM_P2I(s->f00));
    unsigned short *dst = ((unsigned short *)f00) + (dy * pp + dx);
    if (w <= 0 || p->h <= 0)
        return;
#ifdef __LP64__
    long lom_np = 0;
#endif
    for (int row = p->h; row != 0; row--) {
        for (int i = w; i != 0; i--) {
            unsigned char c = *src++;
            if (c != key) {
                *dst = pal[c];
#ifdef __LP64__
                lom_np++;
#endif
            }
            dst++;
        }
        src += srcSkip;
        dst += dstSkip;
    }
    LOM_CNTN(19, lom_np);
}
