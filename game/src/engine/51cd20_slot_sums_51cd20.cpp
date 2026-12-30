#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
#ifdef __LP64__
void *__stdcall g11_51b870(int x) __asm__("__Z11call_51b870i");
struct D2QR {
    int p0;
    int a, b, c;
    int p10;
};
struct D2Q {
    char p00[0x68];
    char lom_gap_0[60]; int f68;
    int f6c;
    D2QR *f70;
    int f74;
    char p78[0xc0 - 0x78];
    int fc0; int  fc4; int  fc8; int  fcc; int  fd0; int  fd4; int  fd8; int  fdc;
    G9Tm *region_map_get() __asm__("__ZN4G9Ob14region_map_getEv");
    void ai_resize_region_data() __asm__("__ZN4D2Rg21ai_resize_region_dataEv");
    int f51c9b0(int i) __asm__("__ZN4G11U26diplomacy_get_relationshipEi");
    void f51cab0(G9Ob *o, unsigned mask, int *a, int *b, int *c) __asm__("__ZN4D2Sl16sum_slots_51cab0EP4G9ObjPiS2_S2_");
    void f51cb30(G9Ob *o, G9Ob *p, int *a, int *b, int *c) __asm__("__ZN4D2Q216slot_scan_51cb30EP4G9ObS1_PiS2_S2_");
    void slot_sums_51cd20(int id);
};
void D2Q::slot_sums_51cd20(int id)
{
    int i;
    int s1;
    struct { int s2, a, b, c, s3; G9Ob *o; int n, x, y, z; } T;
    int off = 0;
    fc0 = 0;
    fc4 = 0;
    fc8 = 0;
    fcc = 0;
    fd0 = 0;
    fd4 = 0;
    fd8 = 0;
    fdc = 0;
    T.o = (G9Ob *)g11_51b870(id);
    if (T.o != 0) {
        f51cab0(T.o, 1, &T.x, &T.y, &T.z);
        s1 = 0;
        T.s2 = 0;
        T.s3 = 0;
        T.n = region_map_get()->cnt;
        if (T.n > 0 && T.n != f74)
            ai_resize_region_data();
        for (i = 0; i < T.n; i++) {
            G9Ob *p = (G9Ob *)g11_51b870(i);
            unsigned m = f51c9b0(p->f4c8660());
            if ((m & 0xe) != 0) {
                f51cb30(p, T.o, &T.a, &T.b, &T.c);
                *(int *)((char *)f70 + off + 4) = T.a;
                *(int *)((char *)f70 + off + 8) = T.b;
                *(int *)((char *)f70 + off + 0xc) = T.c;
                T.s2 += T.b;
                s1 += T.a;
                T.s3 += T.c;
            } else {
                *(int *)((char *)f70 + off + 4) = 0;
                *(int *)((char *)f70 + off + 8) = 0;
                *(int *)((char *)f70 + off + 0xc) = 0;
            }
            off += 0x14;
        }
        fc0 = T.x;
        fc4 = T.y;
        fc8 = T.z;
        if (s1 == 0) {
            if (T.s2 != 0) {
                fcc = T.x;
                fc0 = 0;
                return;
            }
            fc0 = 0;
            fc8 = T.z + T.x;
        }
    }
}
#else
int __stdcall g11_51b870(int x);
struct D2QR {
    int p0;
    int a, b, c;
    int p10;
};
struct D2Q {
    char p00[0x68];
    int f68;
    int f6c;
    D2QR *f70;
    int f74;
    char p78[0xc0 - 0x78];
    int fc0, fc4, fc8, fcc, fd0, fd4, fd8, fdc;
    G9Tm *region_map_get();
    void ai_resize_region_data();
    int f51c9b0(int i);
    void f51cab0(G9Ob *o, unsigned mask, int *a, int *b, int *c);
    void f51cb30(G9Ob *o, G9Ob *p, int *a, int *b, int *c);
    void slot_sums_51cd20(int id);
};
void D2Q::slot_sums_51cd20(int id)
{
    int i;
    int s1;
    struct { int s2, a, b, c, s3; G9Ob *o; int n, x, y, z; } T;
    int off = 0;
    fc0 = 0;
    fc4 = 0;
    fc8 = 0;
    fcc = 0;
    fd0 = 0;
    fd4 = 0;
    fd8 = 0;
    fdc = 0;
    T.o = (G9Ob *)g11_51b870(id);
    if (T.o != 0) {
        f51cab0(T.o, 1, &T.x, &T.y, &T.z);
        s1 = 0;
        T.s2 = 0;
        T.s3 = 0;
        T.n = region_map_get()->cnt;
        if (T.n > 0 && T.n != f74)
            ai_resize_region_data();
        for (i = 0; i < T.n; i++) {
            G9Ob *p = (G9Ob *)g11_51b870(i);
            unsigned m = f51c9b0(p->f4c8660());
            if ((m & 0xe) != 0) {
                f51cb30(p, T.o, &T.a, &T.b, &T.c);
                *(int *)((char *)f70 + off + 4) = T.a;
                *(int *)((char *)f70 + off + 8) = T.b;
                *(int *)((char *)f70 + off + 0xc) = T.c;
                T.s2 += T.b;
                s1 += T.a;
                T.s3 += T.c;
            } else {
                *(int *)((char *)f70 + off + 4) = 0;
                *(int *)((char *)f70 + off + 8) = 0;
                *(int *)((char *)f70 + off + 0xc) = 0;
            }
            off += 0x14;
        }
        fc0 = T.x;
        fc4 = T.y;
        fc8 = T.z;
        if (s1 == 0) {
            if (T.s2 != 0) {
                fcc = T.x;
                fc0 = 0;
                return;
            }
            fc0 = 0;
            fc8 = T.z + T.x;
        }
    }
}
#endif
