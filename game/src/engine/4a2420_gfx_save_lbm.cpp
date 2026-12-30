#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
extern char g_55c978[];
extern char g_55c970[];
extern char g_55c968[];
#ifdef __LP64__
struct G7Pbm {
    unsigned char *data;
    int w;
    int lom_sp0;
    int h;
    int lom_sp1;
    int pitch;
    int lom_sp2;
    lom_iptr x10;
    unsigned flags;
#define G7_PAL(o) LOM_I2P(char *, LOM_X10V(*(o)))
#else
struct G7Pbm {
    unsigned char *data;
    int w;
    int h;
    int pitch;
    unsigned short *pal;
#define G7_PAL(o) ((char *)(o)->pal)
#endif
    int gfx_save_lbm(char *name);
};
int G7Pbm::gfx_save_lbm(char *name)
{
    unsigned char hdr[0x28];
    unsigned char sz[4];
    unsigned char buf[4];
    int r, g, b;
    hdr[0] = 'F';
    hdr[1] = 'O';
    hdr[2] = 'R';
    hdr[3] = 'M';
    hdr[4] = 0;
    hdr[5] = 0;
    hdr[6] = 0;
    hdr[7] = 0;
    hdr[8] = 'P';
    hdr[9] = 'B';
    hdr[10] = 'M';
    hdr[11] = ' ';
    hdr[12] = 'B';
    hdr[13] = 'M';
    hdr[14] = 'H';
    hdr[15] = 'D';
    hdr[16] = 0;
    hdr[17] = 0;
    hdr[18] = 0;
    hdr[19] = 20;
    hdr[20] = (unsigned char)(w >> 8);
    hdr[21] = (unsigned char)w;
    hdr[22] = (unsigned char)(h >> 8);
    hdr[23] = (unsigned char)h;
    hdr[24] = 0;
    hdr[25] = 0;
    hdr[26] = 0;
    hdr[27] = 0;
    hdr[28] = 8;
    hdr[29] = 0;
    hdr[30] = 1;
    hdr[31] = 0;
    hdr[32] = 0;
    hdr[33] = 0;
    hdr[34] = 1;
    hdr[35] = 1;
    hdr[36] = (unsigned char)(w >> 8);
    hdr[37] = (unsigned char)w;
    hdr[38] = (unsigned char)(h >> 8);
    hdr[39] = (unsigned char)h;
    void *fp = f539610(name, str_mode_wb);
    if (fp == 0)
        return 0;
    eng_fwrite(hdr, 0x28, 1, fp);
    eng_fwrite(g_55c978, 4, 1, fp);
    sz[0] = 0;
    sz[1] = 0;
    sz[2] = 3;
    sz[3] = 0;
    eng_fwrite(sz, 4, 1, fp);
    for (int i = 0; i < 0x200; i += 2) {
        ((S12Core *)&g_584ae8)->pixel16_to_rgb(&r, &g, &b, *(unsigned short *)(G7_PAL(this) + i));
        buf[0] = (unsigned char)r;
        buf[1] = (unsigned char)g;
        buf[2] = (unsigned char)b;
        eng_fwrite(&buf[0], 1, 1, fp);
        eng_fwrite(&buf[1], 1, 1, fp);
        eng_fwrite(&buf[2], 1, 1, fp);
    }
    eng_fwrite(g_55c970, 4, 1, fp);
    int p0 = g7_53ac20(fp);
    eng_fwrite(g_55c968, 4, 1, fp);
    int total = 0;
    for (int y = 0; y < h; y++) {
        unsigned char *s = data + y * pitch;
        int left = w;
        while (left != 0) {
            buf[3] = s[0];
            int n = 1;
            while (s[n] == buf[3] && n < left && n < 0x7f)
                n++;
            if (n < 3) {
                n = 1;
                int e = 3;
                while (n < left && e < 0x81) {
                    if (e - 1 < left && s[n] == s[n + 1] && e < left && s[n] == s[n + 2] && e + 1 < left && s[n] == s[n + 3])
                        break;
                    n++;
                    e++;
                }
                *(unsigned char *)&name = (unsigned char)(n - 1);
                eng_fwrite(&name, 1, 1, fp);
                eng_fwrite(s, n, 1, fp);
                total += n + 1;
            } else {
                *(unsigned char *)&name = (unsigned char)(1 - n);
                eng_fwrite(&name, 1, 1, fp);
                eng_fwrite(&buf[3], 1, 1, fp);
                total += 2;
            }
            left -= n;
            s += n;
        }
    }
    if (total & 1) {
        *(unsigned char *)&name = 0;
        eng_fwrite(&name, 1, 1, fp);
        total++;
    }
    unsigned t = total + 0x330;
    sz[0] = (unsigned char)(t >> 24);
    sz[1] = (unsigned char)(t >> 16);
    sz[2] = (unsigned char)(t >> 8);
    sz[3] = (unsigned char)t;
    g7_53a140(fp, 4, 0);
    eng_fwrite(sz, 4, 1, fp);
    t = total;
    sz[0] = (unsigned char)(t >> 24);
    sz[1] = (unsigned char)(t >> 16);
    sz[2] = (unsigned char)(t >> 8);
    sz[3] = (unsigned char)t;
    g7_53a140(fp, p0, 0);
    eng_fwrite(sz, 4, 1, fp);
    eng_free(fp);
    return 1;
}
