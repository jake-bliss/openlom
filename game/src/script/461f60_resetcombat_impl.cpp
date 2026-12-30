extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap7.h"

#include "../../include/lom/game/script/ops_w4c2.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/uslot.h"
extern char g_5a7990[];
extern char g_5a7994[];
#define W4C2_G(a) (*(int *)(a))
#define W4C2_SUMUNITS(e, sum) \
    do { \
        int k = 0; \
        sum = 0; \
        if (W4C2_FLD(e, 0x4c) > 0) { \
            int *p = (int *)(e + 0xcc); \
            do { \
                int a = W4C2_FLD(e, 0x28); \
                int r; \
                if ((p[7] & 8) == 0) { \
                    r = *p; \
                } else { \
                    p[7] &= ~8; \
                    char *u = ((W4c2Un *)LOM_UBACK(p, 8, (p - 2)))->f521e00(); \
                    if (!u) { \
                        *p = 1; \
                        r = 1; \
                    } else if ((char)W4C2_FLD(u, 0x104) == 6 && !(W4C2_FLD(u, 0x104) & 0x100)) { \
                        r = ((W4c2Un *)LOM_UBACK(p, 8, (p - 2)))->f522080(u, a, k); \
                    } else { \
                        *p = 1; \
                        r = 1; \
                    } \
                } \
                p += 0x13; \
                sum += r; \
                k++; \
            } while (k < W4C2_FLD(e, 0x4c)); \
        } \
    } while (0)
#ifdef __LP64__
#define W4C2_COPY(d, s) lom_urow_copy(d, s, 1)
#else
#define W4C2_COPY(d, s) \
    for (int n = 0x13; n != 0; n--) \
        *d++ = *s++
#endif
#define W4C2_RECORD(e, cntp, cmp, dst) \
    do { \
        int c = *(int *)(cntp); \
        if (c < 0xf) { \
            int j = 0; \
            if (c > 0) { \
                int *q = (int *)(cmp); \
                do { \
                    if (*q == W4C2_FLD(e, 0xe4)) \
                        break; \
                    j++; \
                    q += 0x13; \
                } while (j < c); \
            } \
            if (c <= j) { \
                int *s = (int *)(e + 0xc4); \
                int *d = (int *)((dst) + c * 0x4c); \
                W4C2_COPY(d, s); \
                (*(int *)(cntp))++; \
            } \
        } \
    } while (0)
void W4c2Cb::f461f60()
{LOM_UNSHIFTED("src/vm/461f60_resetcombat_impl.cpp: view unknown step: V:__ZN6W4c2Cb7f461f60Ev:p:74861@src/vm/461f60_resetcombat_impl.cpp + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp"); LOM_UNSHIFTED("src/vm/461f60_resetcombat_impl.cpp: view unknown step: V:__ZN6W4c2Cb7f461f60Ev:p:76031@src/vm/461f60_resetcombat_impl.cpp + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp"); LOM_UNSHIFTED("src/vm/461f60_resetcombat_impl.cpp: view unknown step: V:__ZN6W4c2Cb7f461f60Ev:p:77369@src/vm/461f60_resetcombat_impl.cpp + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp");
    char *t = (char *)this;
#define n660 (t + 0x660)
#define nc3c (t + 0xc3c)
#define list (t + 0x4848)
    ((W4c2Rc *)&g_584ae8)->f489ff0();
    w4c2_f48cd80();
    W4C2_FLD(t, 29300) = 0;
    W4C2_FLD(t, 29304) = 0;
    W4C2_FLD(t, 29308) = 0;
    W4C2_FLD(t, 29312) = 0;
    W4C2_FLD(t, 168932) = 0;
    W4C2_FLD(t, 29344) = 0;
    W4C2_FLD(t, 29348) = 0;
    W4C2_FLD(t, 29352) = -1;
    W4C2_FLD(t, 29356) = 0;
    ((W4c2Ob *)(t + (2568)))->f4117f0(0);
    ((W4c2Ob *)(t + (4984)))->f4117f0(0);
    char *e = ((W4c2Li *)(t + (29656)))->f4fbe60(0, 0);
    while (e) {
        ((W4c2En *)e)->f4176d0(0);
        W4C2_FLD(e, 96) &= 0xfbffffff;
        if (!((W4c2En *)e)->f407d50()) {
            int a = ((W4c2Vt *)e)->a15();
            int b = ((W4c2Vt *)(t + (2568)))->a15();
            if (a == b) {
                int sum;
                do { int k = 0; sum = 0; if (PF(e, int, 152) > 0) { int *p = (int *)(e + (400)); do { int a = PF(e, int, 80); int r; if ((p[(12)] & 8) == 0) { r = *p; } else { p[(12)] &= ~8; char *u = ((W4c2Un *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f521e00(); if (!u) { *p = 1; r = 1; } else if ((char)PF(u, int, 344) == 6 && !(PF(u, int, 344) & 0x100)) { r = ((W4c2Un *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f522080(u, a, k); } else { *p = 1; r = 1; } } p += (30); sum += r; k++; } while (k < PF(e, int, 152)); } } while (0);
                W4C2_FLD(t, 29300) += sum;
                int r = ((W4c2En *)e)->f421960();
                W4C2_FLD(t, 29308) += r;
                do { int c = *(int *)(t + (2720)); if (c < 0xf) { int j = 0; if (c > 0) { int *q = (int *)(t + (3008)); do { if (*q == PF(e, int, 440)) break; j++; q += (30); } while (j < c); } if (c <= j) { int *s = (int *)(e + (384)); int *d = (int *)((t + (2952)) + ((lom_ix(c * 0x4c) - 0) / 76 * 120 + 0)); lom_urow_copy(d, s, 1); (*(int *)(t + (2720)))++; } } } while (0);
            } else {
                int sum;
                do { int k = 0; sum = 0; if (PF(e, int, 152) > 0) { int *p = (int *)(e + (400)); do { int a = PF(e, int, 80); int r; if ((p[(12)] & 8) == 0) { r = *p; } else { p[(12)] &= ~8; char *u = ((W4c2Un *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f521e00(); if (!u) { *p = 1; r = 1; } else if ((char)PF(u, int, 344) == 6 && !(PF(u, int, 344) & 0x100)) { r = ((W4c2Un *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f522080(u, a, k); } else { *p = 1; r = 1; } } p += (30); sum += r; k++; } while (k < PF(e, int, 152)); } } while (0);
                W4C2_FLD(t, 29304) += sum;
                int r = ((W4c2En *)e)->f421960();
                W4C2_FLD(t, 29312) += r;
                do { int c = *(int *)(t + (5136)); if (c < 0xf) { int j = 0; if (c > 0) { int *q = (int *)(t + (5424)); do { if (*q == PF(e, int, 440)) break; j++; q += (30); } while (j < c); } if (c <= j) { int *s = (int *)(e + (384)); int *d = (int *)((t + (5368)) + ((lom_ix(c * 0x4c) - 0) / 76 * 120 + 0)); lom_urow_copy(d, s, 1); (*(int *)(t + (5136)))++; } } } while (0);
            }
        }
        if (((W4c2En *)e)->f407d60() != 0) {
            int a = ((W4c2Vt *)e)->a15();
            int b = ((W4c2Vt *)(t + (2568)))->a15();
            if (a == b) {
                int sum;
                do { int k = 0; sum = 0; if (PF(e, int, 152) > 0) { int *p = (int *)(e + (400)); do { int a = PF(e, int, 80); int r; if ((p[(12)] & 8) == 0) { r = *p; } else { p[(12)] &= ~8; char *u = ((W4c2Un *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f521e00(); if (!u) { *p = 1; r = 1; } else if ((char)PF(u, int, 344) == 6 && !(PF(u, int, 344) & 0x100)) { r = ((W4c2Un *)((char *)(p) - (0 - lom_cm(lom_offmap7_v, lom_offmap7_s, 7, 0 - lom_ix(lom_slot_in(8))))))->f522080(u, a, k); } else { *p = 1; r = 1; } } p += (30); sum += r; k++; } while (k < PF(e, int, 152)); } } while (0);
                W4C2_FLD(t, 29300) += sum;
                int r = ((W4c2En *)e)->f421960();
                W4C2_FLD(t, 29308) += r;
                do { int c = *(int *)(t + (2720)); if (c < 0xf) { int j = 0; if (c > 0) { int *q = (int *)(t + (3008)); do { if (*q == PF(e, int, 440)) break; j++; q += (30); } while (j < c); } if (c <= j) { int *s = (int *)(e + (384)); int *d = (int *)((t + (2952)) + ((lom_ix(c * 0x4c) - 0) / 76 * 120 + 0)); lom_urow_copy(d, s, 1); (*(int *)(t + (2720)))++; } } } while (0);
            }
        }
        e = ((W4c2Li *)(t + (29656)))->f4fbe60(e, 0);
    }
    ((W4c2Ob *)(t + (2568)))->f415c20(0, -1);
    ((W4c2Ob *)(t + (4984)))->f415c20(0, -1);
    e = ((W4c2Li *)(t + (29656)))->f4fbe60(0, 0);
    while (e) {
        *(unsigned char *)(e + (2360)) = 0xff;
        int a = ((W4c2Vt *)e)->a15();
        int b = ((W4c2Vt *)(t + (2568)))->a15();
        char *o = (a == b) ? (t + (2568)) : (t + (4984));
        int j = 0;
        int cnt = W4C2_FLD(o, 152);
        if (cnt > 0) {
            int *q = (int *)(o + (440));
            do {
                if (*q == W4C2_FLD(e, 440)) {
                    *(char *)(e + (2360)) = (char)j;
                    break;
                }
                j++;
#ifdef __LP64__
                q = (int *)lom_urow_step(q, 1);
#else
                q += 0x13;
#endif
            } while (j < cnt);
        }
        e = ((W4c2Li *)(t + (29656)))->f4fbe60(e, 0);
    }
    ((W4c2Mp *)(t + (29616)))->f4a9ad0();
    ((W4c2Li *)(t + (29656)))->f460440();
    ((W4c2Ac *)&g_584ae8)->f51a860(W4C2_FLD(t, 32148), W4C2_FLD(t, 32152));
    ((W4c2Aq *)&g_579458)->f45a0e0(W4C2_G(LOM_P2I(&g_5ae9c4)), W4C2_G(LOM_P2I(&map_height)));
    ((W4c2Li *)(t + (29656)))->f4f76b0();
    W4C2_FLD(t, 32220) = 0;
    if (W4C2_G(LOM_P2I(&g_5a7d90) + W4C2_G(LOM_P2I(&local_player_record_index)) * 0x400) != W4C2_FLD(t, 2712) &&
        W4C2_G(LOM_P2I(&g_5a7d90) + W4C2_G(LOM_P2I(&local_player_record_index)) * 0x400) != W4C2_FLD(t, 5128))
        ((W4c2Vt *)&g_5876d0)->a10(W4C2_G(LOM_P2I(&g_5a7990)) / 2, W4C2_G(LOM_P2I(&g_5a7994)) / 2, 0x140, 0xc0);
    if (W4C2_G(LOM_P2I(&g_5a7d90) + W4C2_G(LOM_P2I(&local_player_record_index)) * 0x400) == W4C2_FLD(t, 2712)) {
        int v = ((W4c2Mp *)&g_5ae958)->f406a80(W4C2_FLD(t, 2712), -1);
        ((W4c2Ac *)&g_5876d0)->f51ab30(v % W4C2_G(LOM_P2I(&g_5ae9c4)), v / W4C2_G(LOM_P2I(&g_5ae9c4)), 0x140, 0xc0);
    }
    if (W4C2_G(LOM_P2I(&g_5a7d90) + W4C2_G(LOM_P2I(&local_player_record_index)) * 0x400) == W4C2_FLD(t, 5128)) {
        int v = ((W4c2Mp *)&g_5ae958)->f406a80(W4C2_FLD(t, 5128), -1);
        ((W4c2Ac *)&g_5876d0)->f51ab30(v % W4C2_G(LOM_P2I(&g_5ae9c4)), v / W4C2_G(LOM_P2I(&g_5ae9c4)), 0x140, 0xc0);
    }
    ((W4c2Li *)(t + (29656)))->f420310();
    int i1 = W4C2_FLD(t, 2712);
    char *pa = (i1 < 0 || i1 > 0xf) ? 0 : t + (32256) + ((lom_ix(i1 * 0x1d84) - 0) / 7556 * 8384 + 0);
    int i2 = W4C2_FLD(t, 5128);
    char *pb = (i2 < 0 || i2 > 0xf) ? 0 : t + (32256) + ((lom_ix(i2 * 0x1d84) - 0) / 7556 * 8384 + 0);
    if (pa)
        ((W4c2Pt *)pa)->f4bb160(1);
    if (pb)
        ((W4c2Pt *)pb)->f4bb160(2);
    unsigned u = this->f460fb0();
    W4C2_FLD(t, 32180) = u;
    this->f460eb0(W4C2_FLD(t, 32168));
    w4c2_f48cdb0();
}
