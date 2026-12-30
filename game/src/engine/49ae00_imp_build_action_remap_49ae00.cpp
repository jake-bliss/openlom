#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/save_load.h"
#include "../../include/lom/lp64.h"
extern int g_583718;
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
extern "C" char *__cdecl f53a220(char *, const char *, unsigned);
extern "C" char *__cdecl f53ae60(const char *, int);
extern "C" int __cdecl f53ae00(const char *, const char *, ...);
extern "C" int __cdecl f547c60(const char *, const char *, unsigned);
struct E2Ed {
#ifdef __LP64__
    lom_iptr p0;
    int n, flags;
#else
    int p0, n, flags;
#endif
    int name_list_find(const char *s) __asm__("__ZN4G6Ls14name_list_findEPKc");
};
struct E2Fl {
#ifdef __LP64__
    lom_iptr a;
    long b, c;
    unsigned d;
    int e;
#else
    int a, b, c, d, e;
#endif
    E2Fl(const char *p, int k, lom_iptr z, int y, int w) __asm__("__lom_thisret___ZN4E3Rd16file_read_4fe720EPKcjPcii");
    ~E2Fl() __asm__("__lom_thisret___ZN5G10Fi14free_if_4fe9c0Ev");
};
struct E2Im {
    int p0;
    int *tab;
    int cnt;
    void imp_build_action_remap(const char *name, E2Ed *q);
};
void E2Im::imp_build_action_remap(const char *name, E2Ed *q)
{
    char msg[0xc8];
    char hdr[0x800];
    char base[0x104];
    if (tab != 0) {
        eng_dbg_free(tab, eng_dbg_file, 0x3eb, 0);
        tab = 0;
        g_583718 -= cnt * 4;
    }
    lom_cst(8, &(cnt),  (q->n));
    tab = (int *)eng_dbg_alloc(cnt * 4, eng_dbg_file, 0x3fa, 0);
    const char *err;
    if (tab == 0) {
        lom_cst(8, &(cnt),  (0));
        err = "%s: failed to create sequence table\r\n";
    } else {
        g_583718 += cnt * 4;
        if (cnt >= 1) {
            int fill = (q->flags & 1) != 0 ? 0 : -1;
            for (int i = 0; i < cnt; ) {
                i++;
                tab[i - 1] = fill;
            }
            f53a220(base, name, 0x103);
            base[0x103] = 0;
            char *dot = f53ae60(base, '.');
            if (dot != 0)
                *dot = 0;
            base[0x103 - strlen(".H")] = 0;
            strcat(base, ".H");
            E2Fl fl(base, 2, (lom_iptr)hdr, 0x800, 4);
            const char *p = (const char *)fl.a;
            if (p == 0) {
                f53a090(msg, "%s: failed to load header %s\r\n", name, base);
                OutputDebugStringA(msg);
            } else {
                char c0 = *p;
                while (c0 != 0) {
                    int nl = 0, cr = 0;
                    unsigned len = 0;
                    if (*p != 0) {
                        const char *q2 = p;
                        do {
                            char c = *q2;
                            if (c == '\n') {
                                if (nl) break;
                                nl = 1;
                            } else if (c == '\r') {
                                if (cr) break;
                                cr = 1;
                            } else if (cr || nl)
                                break;
                            if (len < 199)
                                msg[len] = c;
                            len++;
                            q2++;
                        } while (*q2 != 0);
                    }
                    p += len;
                    if (len < 200)
                        msg[len] = 0;
                    else
                        msg[199] = 0;
                    if (f547c60("#define", msg, strlen("#define")) == 0) {
                        char *us = f53ae60(msg, '_');
                        int val;
                        char nm[0xc8];
                        if (us != 0 && f53ae00(us + 1, "%s %d", nm, &val) == 2) {
                            int k = q->name_list_find(nm);
                            if (k != -1)
                                tab[k] = val;
                        }
                    }
                    c0 = *p;
                }
            }
            return;
        }
        err = "%s: sequence_table_size<1\r\n";
    }
    f53a090(msg, err, name);
    OutputDebugStringA(msg);
}
