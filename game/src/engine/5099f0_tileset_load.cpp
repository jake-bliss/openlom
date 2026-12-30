extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
struct TsRec {
    int x;
    char name[0x34];
    int v[8];
};
struct TsRd {
    char *buf;
    int status;
    char lom_gap_0[4]; unsigned len;
    char lom_gap_1[4]; unsigned flags;
    unsigned pos;
    char *f4fe9f0(char *out, int n) __asm__("__ZN3Buf13buf_read_lineEPci");
    TsRd(const char *name, unsigned fl, char *dst, int cap, int idx) __asm__("__lom_thisret___ZN4E3Rd16file_read_4fe720EPKcjPcii");
    ~TsRd() __asm__("__lom_thisret___ZN5G10Fi14free_if_4fe9c0Ev");
};
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/res_mgr.h"
extern ResMgr g_584ae8;
char *__cdecl f53ae60(const char *, int);
int __cdecl f548ed0(const char *, const char *, unsigned);
int __cdecl f53ae00(const char *, const char *, ...);
int __cdecl f53a090(char *, const char *, ...);
void __cdecl f53a8b0(const char *, char *, char *, char *, char *);
struct TsLoad {
    char p00[0x10];
    char lom_gap_0[8]; TsRec *terr;
    char p14[0x40 - 0x14];
    char lom_gap_1[32]; char name[0x104];
    int w;
    int h;
    int tsw;
    int tsh;
    void f5098a0(char *);
    void f5098d0(const char *);
    unsigned f509980(char *);
    int f508f30(int, int) __asm__("__ZN1S1fEii$c7e1b87f");
    int f508ff0(int, int, int *) __asm__("__ZN6S12Tab2goEiiP7S12Vec8");
    int tileset_alloc(int, int, int) __asm__("__ZN7TdAlloc13tileset_allocEiii");
    int tileset_load(const char *file);
};
#ifdef __LP64__
void __stdcall strip_ctrl(char *);
void __stdcall tileset_report_parse_error(char *);
unsigned __stdcall tileset_parse_type_mask(char *);
#define TS_STRIP(l) strip_ctrl(l)
#define TS_ERR(l) tileset_report_parse_error(l)
#define TS_MASK(l) tileset_parse_type_mask(l)
#else
#define TS_STRIP(l) f5098a0(l)
#define TS_ERR(l) f5098d0(l)
#define TS_MASK(l) f509980(l)
#endif
int TsLoad::tileset_load(const char *file)
{
    char data[0xc350];
    TsRd rd(file, 0, data, 0xc350, 1);
    if (rd.buf == 0)
        return 0;
    tsh = 0;
    name[0] = 0;
    h = 0;
    w = 0;
    tsw = 0;
    int maxid = 0;
    int count = 0;
    const char *kw[5] = {"LBM=%s", "TILES=%d,%d", "TILESIZE=%d,%d", "TERRAINTYPE=%d,%d,\"%[^\"]\",%d,%d,%d,%d,%d,%d,%d,%d", "TILE=%d,%d,%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,]"};
    for (int pass = 0; pass < 2; pass++) {
        char line[100];
        while (rd.f4fe9f0(line, 100)) {
            TS_STRIP(line);
            int k = 0;
            int off;
            do {
                const char *s = kw[k];
                off = f53ae60(s, '=') - s + 1;
                if (f548ed0(line, s, off) == 0)
                    break;
                k++;
            } while (k < 5);
            switch (k) {
            case 0:
                if (pass == 0) {
                    char drive[4];
                    char dir[0x100];
                    char fname[0x100];
                    char ext[0x100];
                    f53a8b0(file, drive, dir, fname, ext);
                    f53a090(name, "%s%s%s", drive, dir, line + off);
                }
                break;
            case 1:
                if (pass == 0) {
                    if (f53ae00(line, "TILES=%d,%d", &w, &h) != 2)
                        TS_ERR(line);
                }
                break;
            case 2:
                if (pass == 0) {
                    if (f53ae00(line, "TILESIZE=%d,%d", &tsw, &tsh) != 2)
                        TS_ERR(line);
                }
                break;
            case 3: {
                int id;
                TsRec r;
                if (f53ae00(line, "TERRAINTYPE=%d,%d,\"%[^\"]\",%d,%d,%d,%d,%d,%d,%d,%d", &id, &r.x, r.name, &r.v[0], &r.v[1], &r.v[2], &r.v[3], &r.v[4], &r.v[5], &r.v[6], &r.v[7]) == 11) {
                    if (pass == 0) {
                        if (maxid < id)
                            maxid = id;
                    } else {
                        terr[id] = r;
                    }
                } else {
                    TS_ERR(line);
                }
                break;
            }
            case 4: {
                int a, b;
                char s[8][100];
                if (f53ae00(line, "TILE=%d,%d,%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,],%[^,]", &a, &b, s[0], s[1], s[2], s[3], s[4], s[5], s[6], s[7]) == 10) {
                    if (pass == 0) {
                        if (maxid < b)
                            maxid = b;
                        count++;
                    } else {
                        int out[8];
                        for (int i = 0; i < 8; i++)
                            out[i] = TS_MASK(s[i]);
                        if (f508f30(a, b) == 0)
                            TS_ERR(line);
                        if (f508ff0(a, b, out) == 0)
                            TS_ERR(line);
                    }
                } else {
                    TS_ERR(line);
                }
                break;
            }
            }
        }
        if (pass == 0) {
            if (tileset_alloc(maxid + 1, w * h, count) == 0) {
                g_584ae8.nop_5047d0("TileSet::Load - Init failed\r\n");
                return 0;
            }
            if (rd.len > 0)
                rd.pos = 0;
        }
    }
    return 1;
}
