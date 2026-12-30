#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
void __stdcall map_region_ctor();
void __stdcall map_region_dtor_thunk() __asm__("__ZN4G9Ob21map_region_dtor_thunkEv");
void __stdcall f539eb0(void *, int, int, void (__stdcall *)());
void __stdcall f539ff0(void *, int, int, void (__stdcall *)());
struct E2ObN {
    char p[LOM_SZ(0x19c, 424)];
    E2ObN() __asm__("__lom_thisret___ZN4G9Ob7f4c5200Ev");
    ~E2ObN() __asm__("__lom_thisret___ZN4G9Ob7f4c5210Ev");
    static void *operator new[](__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3f6, 0); }
};
struct E2Tm : G9Tm {
    void tm_regions();
};
void E2Tm::tm_regions()
{
    EnterCriticalSection(cs);
    int i = 0;
    int n = 0;
    int nreg = 0;
    if (region_map_alloc_work_queue()) {
        int j = 0;
        f1b8 = 0;
        if (0 < ac) {
            int off = 0;
            do {
                *LOM_I2P(char *, LOM_P2I(a0) + off) = (char)0xff;
                *LOM_I2P(short *, LOM_P2I(a0) + 2 + off) = 0;
                *LOM_I2P(short *, LOM_P2I(a0) + 4 + off) = 0;
                *LOM_I2P(unsigned char *, LOM_P2I(a0) + 1 + off) &= 1;
                j++;
                off += 6;
            } while (j < ac);
        }
        int k = 0;
        if (0 < ac) {
            do {
                if (a0[i] == (char)0xff && (a0[i + 1] & 1) == 0) {
                    region_map_flood_region_id((int *)k, (char)n);
                    n++;
                }
                k++;
                i += 6;
                nreg = n;
            } while (k < ac);
        }
        unsigned cnt1, cnt2;
        do {
            i = 0;
            cnt2 = 0;
            cnt1 = 0;
            if (0 < ac) {
                int off = 0;
                do {
                    if (a0[off] == (char)0xff) {
                        n = 0;
                        do {
                            int cell = region_map_wrapped_neighbor(i, n);
                            char c = a0[cell * 6];
                            if (c != (char)0xff) {
                                a0[off] = c;
                                cnt2++;
                                goto next;
                            }
                            n++;
                        } while (n < 8);
                        cnt1++;
                    }
                next:
                    i++;
                    off += 6;
                    n = nreg;
                } while (i < ac);
            }
        } while ((cnt1 & cnt2) != 0);
        G9Sc *old = arr;
        if (old != 0 && cnt != n) {
            if (old != 0) {
                f539eb0(old, LOM_SZ(0x19c, 424), lom_vec_count(old), map_region_dtor_thunk);
                if ((int *)lom_vec_base(old) != 0)
                    eng_dbg_free((int *)lom_vec_base(old), eng_dbg_file, 0x3f6, 0);
            }
            arr = 0;
        }
        if (arr == 0) {
            G9Sc *na = (G9Sc *)new E2ObN[n];
            arr = na;
            if (na == 0)
                goto out;
        }
        i = 0;
        cnt = n;
        if (0 < n) {
            n = 0;
            do {
                lom_iptr e = n + LOM_P2I(arr);
                n += LOM_SZ(0x19c, 424);
                ((G9Ob *)LOM_I2P(char *, e))->i14 = i;
                i++;
            } while (i < cnt);
        }
        unsigned t = 0;
        if (0 < cnt) {
            int base = 0;
            do {
                int cx = 0;
                int num = 0;
                int sx = 0;
                int sy = 0;
                if (0 < ac) {
                    int off = 0;
                    do {
                        if ((unsigned char)a0[off] == t) {
                            num++;
                            sx += cx % a4;
                            sy += cx / a4;
                            int d = 0;
                            do {
                                int cell = region_map_wrapped_neighbor(cx, d);
                                unsigned v = (unsigned char)a0[cell * 6];
                                if (v != t)
                                    ((G9Ob *)((char *)arr + base))->map_region_add_adjacency(cx, v);
                                d++;
                            } while (d < 8);
                        }
                        cx++;
                        off += 6;
                    } while (cx < ac);
                }
                if (num != 0)
                    *(int *)((char *)arr + base) = (sy / num) * a4 + sx / num;
                t++;
                *(int *)((char *)arr + base + 4) = num;
                base += LOM_SZ(0x19c, 424);
            } while ((int)t < cnt);
        }
    }
out:
    LeaveCriticalSection(cs);
}
