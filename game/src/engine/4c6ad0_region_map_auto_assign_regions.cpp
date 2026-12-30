#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/late_classes_regions.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
struct City4c6ad0 {
    char p00[LOM_SZ(0x74, 188)];
    int f74;
    char p78[LOM_SZ(8, 8)];
    int f80;
};
#define CITY_F(x, f) (((City4c6ad0 *)(x))->f)
#else
#define CITY_F(x, f) ((x)->f)
#endif
struct J2ObHd {
    int a, b;
    unsigned char c8, c9;
    char *s;
    int i10, i14;
};
extern char g_55da24[];
extern char g_55da40[];
void J2Tm::region_map_auto_assign_regions()
{
    EnterCriticalSection(cs);
    char a[40];
    char b[40];
    int ew[40];
    int d[40];
    J2Ent *pe[20];
    int n = 0;
    int n2;
    J2Ent **pp;
    G9Sc *old;
    J2Ent *e = ((J2Tbl *)&map_entity_table)->f4fbe60(0, 3);
    while (e) {
        if (n >= 20) {
            ((J2Res *)&g_584ae8)->f5047d0((const char *)&g_55da24);
            goto out;
        }
        b[n] = (char)(1 << CITY_F(e, f80));
        a[n] = (char)(1 << CITY_F(e, f74));
        pe[n] = e;
        ew[n] = 1;
        d[n] = lom_cld(8, &(e->loc));
        n++;
        e = ((J2Tbl *)&map_entity_table)->f4fbe60(e, 3);
    }
    n2 = 0;
    e = ((J2Tbl *)&map_entity_table)->f4fbe60(0, 2);
    if (e) {
      pp = pe;
      while (e) {
        if (e->f58 == 0xd) {
            if (n2 >= 20) {
                ((J2Res *)&g_584ae8)->f5047d0((const char *)&g_55da40);
                goto out;
            }
            n2++;
            *pp = e;
            pp++;
            a[n] = 0;
            b[n] = 0;
            J2Ent *p = e->f43dbb0();
            if (p) {
                b[n] = (char)(1 << CITY_F(p, f80));
                a[n] = (char)(1 << CITY_F(p, f74));
            }
            p = e->f43dbd0();
            if (p) {
                b[n] |= (char)(1 << CITY_F(p, f80));
                a[n] |= (char)(1 << CITY_F(p, f74));
            }
            ew[n] = 0;
            d[n] = lom_cld(8, &(e->loc));
            n++;
        }
        e = ((J2Tbl *)&map_entity_table)->f4fbe60(e, 2);
      }
    }
    {
        int i = 0;
        while (i < ac) {
            a0[i * 6 + 1] = 0;
            int best = 99999;
            int idx = 0;
            int j = 0;
            if (0 < n) {
                do {
                    int dist = ((J2Cm *)&g_5ae958)->f4a8960(i, d[j]);
                    if (ew[j] == 0)
                        dist *= 3;
                    if (dist < best) {
                        best = dist;
                        idx = j;
                    }
                    j++;
                } while (j < n);
            }
            a0[i * 6] = (char)idx;
            i++;
        }
    }
    {
        if (arr != 0 && cnt != n) {
            old = arr;
            if (old != 0) {
                f539eb0(old, LOM_SZ(0x19c, 424), lom_vec_count(old), map_region_dtor_thunk);
                if ((int *)lom_vec_base(old) != 0)
                    eng_dbg_free((int *)lom_vec_base(old), str_storm_h_path_lomse, 0x3f6, 0);
            }
            arr = 0;
        }
        if (arr == 0) {
            G9Sc *na = (G9Sc *)new J2ObN[n];
            arr = na;
            if (na == 0)
                goto out;
        }
    }
    {
        int i = 0;
        cnt = n;
        if (0 < n) {
            int off = 0;
            do {
                lom_iptr q = off + LOM_P2I(arr);
                off += LOM_SZ(0x19c, 424);
                ((J2ObHd *)LOM_I2P(char *, q))->i14 = i;
                i++;
            } while (i < cnt);
        }
    }
    {
        int t = 0;
        if (0 < cnt) {
            int base = 0;
            do {
                int cx, num, sx, sy;
                cx = num = sx = sy = 0;
                if (ac > 0) {
                    do {
                        if ((unsigned char)a0[cx * 6] == t) {
                            num++;
                            sx += cx % a4;
                            sy += cx / a4;
                            int dd = 0;
                            do {
                                int cell = region_map_wrapped_neighbor(cx, dd);
                                int v = (unsigned char)a0[cell * 6];
                                if (v != t) {
                                    ((J2ObN *)((char *)arr + base))->map_region_add_adjacency(cx, v);
                                    if ((unsigned char)a0[cell * 6] > t)
                                        a0[cx * 6 + 1] |= 1;
                                }
                                dd++;
                            } while (dd < 8);
                        }
                        cx++;
                    } while (cx < ac);
                }
                if (num != 0)
                    *(int *)((char *)arr + base) = (sy / num) * a4 + sx / num;
                *(int *)((char *)arr + base + 4) = num;
                {
                    char *q = (char *)arr + base;
                    q[8] = a[t];
                }
                {
                    char *q = (char *)arr + base;
                    q[9] = b[t];
                }
                base += LOM_SZ(0x19c, 424);
                t++;
            } while (t < cnt);
        }
    }
out:
    LeaveCriticalSection(cs);
}
