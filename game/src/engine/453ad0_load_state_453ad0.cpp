extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/types/res_mgr.h"
#include "../../include/lom/types/c_selfarmy420310.h"
struct __attribute__((aligned(8))) E1W22 {
    int v[22];
char lom_gap_0[88]; };
struct __attribute__((aligned(8))) E1W19 {
    int v[19];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) E1W9 {
    int v[9];
char lom_gap_0[36]; };
struct __attribute__((aligned(8))) E1W3 {
    int v[3];
char lom_gap_0[12]; };
struct __attribute__((aligned(8))) E1Sv {
    int v[606];
    void f418f10(const E1Sv *o) __asm__("__ZN7Base44c21army_copy_base_418f10EPKS_");
    void f419d00(const E1Sv *o) __asm__("__ZN6ArmyCp18army_copy_snapshotEPKS_");
};
struct E1Mp {
    void map_set_view_rect(int a, int b, int c, int d) __asm__("__ZN5G7Map17map_set_view_rectEiiii");
    int f4a8540() __asm__("__ZN5G7Map7f4a8540Ev");
    int map_build_combat_map() __asm__("__ZN6J2Bolt20map_build_combat_mapEv");
    int f4a8580(int a) __asm__("__ZN5G7Map7f4a8580Ei");
};
struct E1Ar {
    char p[0x1d84];
    void f4bb160(int a) __asm__("__ZN4G8Tn7f4bb160Ei");
};
struct E1Gc {
    void f45a0e0(int a, int b) __asm__("__ZN8G3Pair4011set_pair_40Eii");
};
struct __attribute__((aligned(8))) E1Ld {
    char p0[0x660];
    char lom_gap_0[936]; E1Sv sv;
    char p1[0x482c - 0x660 - 1504];
    char lom_gap_1[9284]; char mpb[0x4848 - 0x482c];
    char lom_gap_2[12]; char cnb[0x4898 - 0x4848];
    char lom_gap_3[76]; int mw;
    char p3[0x500c - 0x489c];
    char lom_gap_4[428]; int r500c;
    int r5010;
    char p4[0x5068 - 0x5014];
    char lom_gap_5[16]; char arb[16 * 0x1d84];
    char *f453ab0() __asm__("__ZN7G2dGame15game_cmd_453ab0Ev");
    int f482af0(const char *s) __asm__("__ZN4E2Sv9save_gameEPKc");
    void f481610(int a) __asm__("__ZN10E2Gs48161013time_set_viewEi");
    void f45c9e0() __asm__("__ZN4E1Cb13combat_reloadEv");
    int load_state(E1Sv *s);
char lom_gap_6[13248]; };
extern int g_573428, g_57935c, g_579358;
extern char *g_55b890;
extern ResMgr g_584ae8;
extern E1Gc g_579458;
extern int g_5ae9c4, map_height;
void __cdecl f53a760(char *s);
#define MP ((E1Mp *)mpb)
#define CN ((SelfArmy420310 *)cnb)
#define AR(k) ((E1Ar *)(arb + (k) * 0x1d84))
int E1Ld::load_state(E1Sv *s)
{
    E1Sv *d = &sv;
    int id = s->v[(14)];
    d->f418f10(s);
    lom_cst(8, &(d->v[(34)]),  (lom_cld(8, &(s->v[(34)]))));
    lom_cst(8, &(d->v[(36)]),  (lom_cld(8, &(s->v[(36)]))));
    lom_cst(8, &(d->v[(38)]),  (lom_cld(8, &(s->v[(38)]))));
    lom_cst(8, &(d->v[(40)]),  (lom_cld(8, &(s->v[(40)]))));
    lom_cst(8, &(d->v[(42)]),  (lom_cld(8, &(s->v[(42)]))));
    lom_cst(8, &(d->v[(44)]),  (lom_cld(8, &(s->v[(44)]))));
    d->v[(46)] = s->v[(46)];
    d->v[(47)] = s->v[(47)];
    d->v[(48)] = s->v[(48)];
    *(E1W22 *)&d->v[(50)] = *(E1W22 *)&s->v[(50)];
    d->v[(94)] = s->v[(94)];
    for (int i = 0; i < 15; i++)
        *(E1W19 *)&d->v[(((lom_ix(0x31 + i * 19) * 4 - 196) / 76 * 120 + 384) / 4)] = *(E1W19 *)&s->v[(((lom_ix(0x31 + i * 19) * 4 - 196) / 76 * 120 + 384) / 4)];
    lom_cst(8, &(d->v[(546)]),  (lom_cld(8, &(s->v[(546)]))));
    d->v[(548)] = s->v[(548)];
    d->v[(549)] = s->v[(549)];
    d->v[(550)] = s->v[(550)];
    d->v[(551)] = s->v[(551)];
    d->v[(552)] = s->v[(552)];
    d->v[(553)] = s->v[(553)];
    d->v[(554)] = s->v[(554)];
    d->v[(555)] = s->v[(555)];
    *(E1W3 *)&d->v[(556)] = *(E1W3 *)&s->v[(556)];
    *(E1W9 *)&d->v[(562)] = *(E1W9 *)&s->v[(562)];
    lom_cst(8, &(d->v[(580)]),  (lom_cld(8, &(s->v[(580)]))));
    d->v[(582)] = s->v[(582)];
    d->v[(583)] = s->v[(583)];
    lom_cst(8, &(d->v[(584)]),  (lom_cld(8, &(s->v[(584)]))));
    d->v[(586)] = s->v[(586)];
    d->v[(587)] = s->v[(587)];
    d->v[(588)] = s->v[(588)];
    d->v[(589)] = s->v[(589)];
    *(char *)&d->v[(590)] = *(char *)&s->v[(590)];
    lom_cst(8, &(d->v[(592)]),  (lom_cld(8, &(s->v[(592)]))));
    d->v[(594)] = s->v[(594)];
    d->v[(595)] = s->v[(595)];
    d->v[(596)] = s->v[(596)];
    d->v[(597)] = s->v[(597)];
    d->v[(598)] = s->v[(598)];
    *(char *)&d->v[(599)] = *(char *)&s->v[(599)];
    d->v[(600)] = s->v[(600)];
    *(char *)&d->v[(601)] = *(char *)&s->v[(601)];
    d->v[(602)] = s->v[(602)];
    *(char *)&d->v[(603)] = *(char *)&s->v[(603)];
    ((E1Sv *)((char *)this + (4984)))->f419d00(s);
    g_573428 = id;
    int mx = id % mw;
    int my = id / mw;
    MP->map_set_view_rect(mx - 1, my - 1, mx + 1, my + 1);
    g_57935c = id % mw;
    g_579358 = id / mw;
    MP->f4a8540();
    if (f482af0(f453ab0()) == 0)
        return 0;
    f53a760(g_55b890);
    if (MP->map_build_combat_map() == 0) {
        f45c9e0();
        return 0;
    }
    f481610(4);
    MP->f4a8580(0);
    CN->f460440();
    g_584ae8.map_view_set_scroll_limit_pixels(r500c, r5010);
    int ga = g_5ae9c4;
    int gb = map_height;
    g_579458.f45a0e0(ga, gb);
    CN->f420310();
    int k = s->v[(36)];
    E1Ar *a = (k >= 0 && k < 16) ? ((E1Ar *)(arb + ((lom_ix((k) * 0x1d84) - 0) / 7556 * 8384 + 0))) : 0;
    if (a != 0)
        a->f4bb160(1);
    g_584ae8.scene_switch_5000f0(4);
    return 1;
}
