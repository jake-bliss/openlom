extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g9obcall.h"
struct E4Cx {
    int kind, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10;
    void f51b760() __asm__("__ZN4G11H16init_neg1_51b760Ev");
    E4Cx() { f51b760(); }
};
struct __attribute__((aligned(8))) E4Ev {
    int kind; int  side; int  mode; int  v3; int  v4; int  v5; int  v6; int  v7; int  v8;
    void f50b770() __asm__("__ZN4G11Z14clear20_50b770Ev");
    E4Ev() { f50b770(); }
    ~E4Ev() __asm__("__lom_thisret___Z7op_noopP10GameScript");
};
struct __attribute__((aligned(8))) E4Ne {
    char p00[8];
    int f08; int  f0c; int  f10;
    char p14[0x88 - 0x14];
    int *f50a570(int k, int s) __asm__("__ZN5G11Hd19treaty_find_promiseEii");
char lom_gap_0[16]; };
struct E4Sb {
    void f51fe70(E4Cx *c) __asm__("__ZN4D2Fc22ai_dispatch_turn_eventEP5D2Cmd");
};
struct __attribute__((aligned(8))) E4Qy {
    char p00[0x15a8];
    char lom_gap_0[328]; int f15a8;
    char p15ac[0x15d8 - 0x15ac];
    unsigned char f15d8;
    char p15d9[0x1c64 - 0x15d9];
    char lom_gap_1[412]; E4Sb f1c64;
    char pad[0x1d84 - 0x1c64 - 1];
    void f4bc9c0(E4Ev *e) __asm__("__ZN5G8TnN25player_add_historic_eventEP4G8Nd");
    void f4bcb20() __asm__("__ZN4G8Tn7f4bcb20Ev");
    int player_is_local() __asm__("__ZN4G8Tn15player_is_localEv");
char lom_gap_2[88]; };
struct __attribute__((aligned(8))) E4Pt {
    char p00[0xd28];
    char lom_gap_0[72]; E4Ne n[16];
};
struct E4Tb {
    unsigned region_map_id_at_cell(int v) __asm__("__ZN4G9Tm21region_map_id_at_cellEi");
    G9ObCall *region_map_get_region(unsigned v) __asm__("__ZN4G9Tm21region_map_get_regionEi");
};
struct __attribute__((aligned(8))) E4Tn {
    char p0000[0x688];
    char lom_gap_0[976]; int f688;
    char lom_gap_1[4]; char p68c[0x6a8 - 0x68c];
    char lom_gap_2[28]; int f6a8; char lom_gap_3[4]; int  f6ac;
    char lom_gap_4[4]; char p6b0[0xc58 - 0x6b0];
    char lom_gap_5[864]; int fc58;
    char lom_gap_6[4]; char pc5c[0xc64 - 0xc5c];
    char lom_gap_7[8]; int fc64;
    char lom_gap_8[4]; char pc68[0xc84 - 0xc68];
    char lom_gap_9[28]; int fc84; char lom_gap_10[4]; int  fc88;
    char lom_gap_11[4]; char pc8c[0x1264 - 0xc8c];
    char lom_gap_12[912]; int f1264;
    char lom_gap_13[4]; char p1268[0x1840 - 0x1268];
    char lom_gap_14[912]; int f1840;
    char lom_gap_15[4]; char p1844[0x4764 - 0x1844];
    char lom_gap_16[7260]; int f4764; int  f4768;
    char p476c[0x4774 - 0x476c];
    int f4774; int  f4778; int  f477c;
    char p4780[0x4dd8 - 0x4780];
    char lom_gap_17[584]; E4Tb f4dd8;
    char p4ddc[0x5004 - 0x4ddc];
    char lom_gap_18[51]; int f5004;
    char p5008[0x5068 - 0x5008];
    char lom_gap_19[16]; E4Qy pl[16];
    void *f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
    void turn_events_50ba00();
};
struct W4Cx {
    E4Cx c;
    int pad[2];
};
struct __attribute__((aligned(8))) W4Ev {
    E4Ev ea;
    E4Ev eb;
    int pad;
};
void E4Tn::turn_events_50ba00()
{
    W4Cx wc;
    E4Qy *pb;
    E4Qy *pa;
    int i;
    void *u1;
    void *u2;
    void *u3;
    pa = (f6a8 < 0 || f6a8 >= 16) ? 0 : &pl[f6a8];
    pb = (fc84 < 0 || fc84 >= 16) ? 0 : &pl[fc84];
    u1 = f482ac0(f4774, 3);
    u2 = f482ac0(f4774, 2);
    u3 = f482ac0(f4774, 1);
    W4Ev we;
    we.ea.kind = 0;
    we.ea.side = pb->f15a8;
    we.ea.v4 = f5004;
    we.ea.v3 = f5004;
    we.ea.v5 = f4764 - f4768;
    we.ea.v6 = f4768 + f4764;
    we.ea.v7 = 1;
    we.eb = we.ea;
    we.eb.kind = 1;
    we.eb.side = pa->f15a8;
    we.eb.v5 = -we.ea.v5;
    wc.c.a9 = lom_cld(8, &(fc84));
    wc.c.a8 = lom_cld(8, &(f6a8));
    if (pa != 0 && pb != 0) {
        if (f6ac < 1) {
            if (fc88 < 1) {
                we.ea.mode = 3;
                we.eb.mode = we.ea.mode;
            } else {
                we.eb.mode = 0;
                we.ea.mode = 1;
                wc.c.a6 = wc.c.a9;
                wc.c.a7 = wc.c.a8;
            }
        } else if (fc88 < 1) {
            we.ea.mode = 0;
            we.eb.mode = 1;
            wc.c.a6 = wc.c.a8;
            wc.c.a7 = wc.c.a9;
        } else {
            we.ea.mode = 2;
            we.eb.mode = we.ea.mode;
        }
        pa->f4bc9c0(&we.ea);
        pb->f4bc9c0(&we.eb);
        if (u1 == 0) {
            if (u2 == 0) {
                if (u3 == 0)
                    wc.c.kind = 0xc;
                else {
                    wc.c.kind = 0xb;
                    wc.c.a5 = lom_cld(8, &(*(int *)((char *)u3 + (80))));
                }
            } else {
                wc.c.kind = 10;
                wc.c.a4 = lom_cld(8, &(*(int *)((char *)u2 + (80))));
            }
        } else {
            wc.c.kind = 9;
            wc.c.a3 = lom_cld(8, &(*(int *)((char *)u1 + (80))));
        }
        for (i = 0; i < 16; i++) {
            pl[i].f4bcb20();
            wc.c.a1 = lom_cld(8, &(f688));
            wc.c.a2 = lom_cld(8, &(fc64));
            if ((pl[i].f15d8 & 2) != 0 && pl[i].player_is_local() != 0)
                pl[i].f1c64.f51fe70(&wc.c);
        }
        if (f4778 != 0) {
            we.eb.kind = 8;
            we.eb.mode = 0;
            pb->f4bc9c0(&we.eb);
            wc.c.a10 = lom_cld(8, &(f6a8));
            wc.c.kind = 8;
            for (i = 0; i < 16; i++) {
                if ((pl[i].f15d8 & 2) != 0 && pl[i].player_is_local() != 0)
                    pl[i].f1c64.f51fe70(&wc.c);
            }
        }
        if (f477c != 0) {
            we.ea.kind = 8;
            we.ea.mode = 0;
            pa->f4bc9c0(&we.ea);
            wc.c.a10 = lom_cld(8, &(fc84));
            wc.c.kind = 8;
            for (i = 0; i < 16; i++) {
                if ((pl[i].f15d8 & 2) != 0 && pl[i].player_is_local() != 0)
                    pl[i].f1c64.f51fe70(&wc.c);
            }
        }
        {
            int idx = pb->f15a8;
            E4Ne *r;
            if (idx < 0 || idx >= 16)
                r = 0;
            else
                r = &((E4Pt *)pa)->n[idx];
            if (r != 0) {
                unsigned m;
                unsigned h = f4dd8.region_map_id_at_cell(fc58);
                G9ObCall *o = f4dd8.region_map_get_region(h);
                if (o == 0)
                    m = 4;
                else if (o->f4c8660() == pb->f15a8)
                    m = 1;
                else
                    m = (-(unsigned)(o->f4c8660() != pa->f15a8) & 0xfffffff4) + 0x10;
                if ((r->f08 & m) != 0) {
                    we.ea.kind = 6;
                    we.ea.v5 = 0;
                    we.ea.v6 = 0;
                    we.ea.mode = m;
                    pa->f4bc9c0(&we.ea);
                    wc.c.kind = 6;
                    for (i = 0; i < 16; i++) {
                        if ((pl[i].f15d8 & 2) != 0 && pl[i].player_is_local() != 0)
                            pl[i].f1c64.f51fe70(&wc.c);
                    }
                }
            }
        }
        {
            E4Ne *np = ((E4Pt *)pb)->n;
            for (i = 0; i < 16; i++, np++) {
                if (f1840 != 0) {
#ifdef __LP64__
                    E4Ne *q = (i < 0 || i >= 16) ? 0 : &((E4Pt *)pa)->n[i];
#else
                    E4Ne *q = (i < 0 || i >= 16) ? 0 : (E4Ne *)((char *)np + ((char *)pa - (char *)pb));
#endif
                    if (q != 0) {
                        int *pr = q->f50a570(5, pb->f15a8);
                        if (pr != 0 && pr[(6)] <= f5004) {
                            if (pr[(8)] < pr[(4)]) {
                                pr[(8)] += f1840;
                                if (pr[(8)] >= pr[(4)]) {
                                    we.ea.kind = 5;
                                    we.ea.mode = 5;
                                    we.ea.v5 = pr[(8)] - pr[(4)];
                                    we.ea.v6 = lom_cld(8, &(pr[(4)]));
                                    we.ea.side = i;
                                }
                            }
                        }
                    }
                }
                if (f1264 != 0) {
                    E4Ne *q = (i < 0 || i >= 16) ? 0 : np;
                    if (q != 0) {
                        int *pr = q->f50a570(5, pa->f15a8);
                        if (pr != 0 && pr[(6)] <= f5004) {
                            if (pr[(8)] < pr[(4)]) {
                                pr[(8)] += f1264;
                                if (pr[(8)] >= pr[(4)]) {
                                    we.eb.kind = 5;
                                    we.eb.mode = 5;
                                    we.eb.v5 = pr[(8)] - pr[(4)];
                                    we.eb.v6 = lom_cld(8, &(pr[(4)]));
                                    we.eb.side = i;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
