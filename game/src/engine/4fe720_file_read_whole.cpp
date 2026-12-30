#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/types/c_g10pt.h"
extern "C" char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
#ifdef __LP64__
#endif
extern "C" int __stdcall f5338e8(int h, const char *name, int flags, int *out);
extern "C" int __stdcall f5338e2(int h, int *hi);
extern "C" int __stdcall f5338dc(int h, void *buf, int n, int *got, int z);
extern "C" int __stdcall f5338d6(int h);
extern "C" int __cdecl f548ec0(void *fp);
extern "C" int __cdecl f548e10(int fd);
extern "C" int __cdecl f5397f0(void *p, int sz, int n, void *fp);
extern "C" int __cdecl f5394d0(void *fp);
extern int g_584c14;
extern int g_584c08;
extern int g_584bfc[];
struct E3Rd {
    char *buf;
    int status;
    char lom_gap_0[4]; int len;
    char lom_gap_1[4]; unsigned flags;
    int w10;
    E3Rd *file_read_whole(const char *name, unsigned fl, char *dst, int cap, int idx);
};
E3Rd *E3Rd::file_read_whole(const char *name, unsigned fl, char *dst, int cap, int idx)
{
    flags = fl;
    int opt = ((unsigned char)fl >> 1) & 1;
    buf = 0;
    lom_cst(8, &(status),  (0));
    lom_cst(8, &(len),  (0));
    w10 = 0;
    int h;
    int hi;
    int got;
    if (g_584c14 != 0) {
        char path[260];
        strcpy(path, name);
        for (char *p = path; *p; p++) {
            if (*p == '/')
                *p = '\\';
        }
        int ok = f5338e8(g_584bfc[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5786620 + lom_ix(idx) * 4) - 5819424) / 4)], path, 0, &h);
        if (ok == 0 && idx == 0)
            ok = f5338e8(g_584c08, path, 0, &h);
        if (ok != 0) {
            lom_cst(8, &(len),  (f5338e2(h, &hi)));
            if (dst != 0 && cap >= opt + len) {
                buf = dst;
                flags |= 4;
            } else {
                buf = (char *)eng_dbg_alloc(opt + len, eng_dbg_file, 0x3fa, 0);
            }
            if (buf != 0) {
                f5338dc(h, buf, len, &got, 0);
                lom_cst(8, &(status),  (3));
                if (flags & 2)
                    buf[len] = 0;
            } else {
                lom_cst(8, &(status),  (2));
            }
            f5338d6(h);
            return this;
        }
        lom_cst(8, &(status),  (1));
    }
    if (buf == 0 && (g_584c14 == 0 || (flags & 1))) {
#ifdef __LP64__
        void *fp = ((G10Pt &)g_584ae8).file_open_local_or_cd(name);
#else
        void *fp = g_584ae8.get((int)name);
#endif
        if (fp != 0) {
            lom_cst(8, &(len),  (f548e10(f548ec0(fp))));
            hi = 0;
            if (dst != 0 && cap >= opt + len) {
                buf = dst;
                flags |= 4;
            } else {
                buf = (char *)eng_dbg_alloc(opt + len, eng_dbg_file, 0x3fa, 0);
            }
            if (buf != 0) {
                f5397f0(buf, len, 1, fp);
                lom_cst(8, &(status),  (3));
                if (flags & 2)
                    buf[len] = 0;
            } else {
                lom_cst(8, &(status),  (2));
            }
            f5394d0(fp);
            return this;
        }
        lom_cst(8, &(status),  (1));
    }
    return this;
}
