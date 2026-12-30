#define LOM_BIND_0 __asm__("__ZN7T47e99020follower_scalar_dtorEj")
#define LOM_BIND_1 __asm__("__ZN4Cls76vslot1Eii")
#define LOM_BIND_2 __asm__("__ZN4Cls76vslot2Eii")
#define LOM_BIND_3 __asm__("__ZN4Cls76vslot3EPi")
#define LOM_BIND_4 __asm__("__ZN7Holder66vslot4Elii")
#define LOM_BIND_5 __asm__("__ZN4Cls76vslot5Eiii")
#define LOM_BIND_6 __asm__("__ZN4Cls76vslot6Ei")
#define LOM_BIND_7 __asm__("__ZN4Cls76vslot7Ev")
#define LOM_BIND_8 __asm__("__ZN4Cls76vslot8EPv")
#define LOM_BIND_9 __asm__("__ZN4Cls76vslot9EPv")
#define LOM_BIND_10 __asm__("__ZN4Cls77vslot10El")
#define LOM_BIND_12 __asm__("__ZN4Cls77vslot13Ei")
#define LOM_BIND_13 __asm__("__ZN7Holder67vslot14Ev")
#define LOM_BIND_14 __asm__("__ZN7Holder67vslot15Ev")
#define LOM_BIND_15 __asm__("__ZN7Holder67vslot16EPi")
#define LOM_BIND_16 __asm__("__ZN4Cls77vslot17EP2Dc")
#define LOM_BIND_17 __asm__("__ZN4Cls77vslot18EPi")
#define LOM_BIND_18 __asm__("__ZN7Holder67vslot19Ev")
#include "../../include/lom/unit.h"
static const int lom_cv0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72,76,80,84,88,92,104,108,112,116,120,124,128,132,136,140,144,148,152,156,160,164,168,172,176,180,184,188,192,196,200,204,216,220,224,228,232,236,240,244,272,276,280,292,296,300,304,308,312,316,320,348,352,356,368,372,376,380,384,388,392,396,424,428,432,444,448,452,456,460,464,468,472,500,504,508,520,524,528,532,536,540,544,548,576,580,584,596,600,604,608,612,616,620,624,652,656,660,672,676,680,684,688,692,696,700,728,732,736,748,752,756,760,764,768,772,776,804,808,812,824,828,832,836,840,844,848,852,880,884,888,900,904,908,912,916,920,924,928,956,960,964,976,980,984,988,992,996,1000,1004,1032,1036,1040,1052,1056,1060,1064,1068,1072,1076,1080,1108,1112,1116,1128,1132,1136,1140,1144,1148,1152,1156,1184,1188,1192,1204,1208,1212,1216,1220,1224,1228,1232,1260,1264,1268,1280,1284,1288,1292,1296,1300,1304,1308,1336,1340};
static const int lom_cs0[] = {0,4,8,12,16,20,24,28,32,36,40,44,48,52,56,60,64,68,72,76,80,84,88,92,96,100,104,108,112,116,120,124,128,132,136,140,144,148,152,156,160,164,168,172,176,180,184,188,192,196,200,204,208,212,216,220,224,228,232,236,240,244,248,252,256,260,264,268,272,276,280,284,288,292,296,300,304,308,312,316,320,324,328,332,336,340,344,348,352,356,360,364,368,372,376,380,384,388,392,396,400,404,408,412,416,420,424,428,432,436,440,444,448,452,456,460,464,468,472,476,480,484,488,492,496,500,504,508,512,516,520,524,528,532,536,540,544,548,552,556,560,564,568,572,576,580,584,588,592,596,600,604,608,612,616,620,624,628,632,636,640,644,648,652,656,660,664,668,672,676,680,684,688,692,696,700,704,708,712,716,720,724,728,732,736,740,744,748,752,756,760,764,768,772,776,780,784,788,792,796,800,804,808,812,816,820,824,828,832,836,840,844,848,852};
#include "../../include/lom/game/units/unit_classes.h"
#include "../../include/lom/types/c_g1dimp.h"
#include "../../include/lom/types/army_unit.h"
#include "../../include/lom/types/battle_figure.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/c_g12sl.h"
extern int g_5cd2f0;
extern char *g_5cd2f4;
extern char g_msg_55b110[];
struct Ty47 {
    int f522b60() __asm__("__ZN4D2Rj8imp_syncEv");
    int f522c90() __asm__("__ZN5SlotZ24unit_type_get_shadow_impEv");
    int f522de0() __asm__("__ZN5SlotZ23unit_type_get_death_impEv");
};
struct Sub88 {
    void f4b0400(int) __asm__("__ZN7T4b040022mount_sprites_set_typeEi");
    void mount_sprites_set_action(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_actionEj");
    void mount_sprites_set_facing(int) __asm__("__ZN6G7Tr3b24mount_sprites_set_facingEi");
    void f4b0520(int, int) __asm__("__ZN7T4b052018army_helper_4b0520Eii");
};
struct Obj47 {
    void f49cd50(int, int) __asm__("__ZN7T49cd5015army_fwd_49cd50Eii");
    void imp_player_set_heading(int) __asm__("__ZN4G6Sw22imp_player_set_headingEi");
};
struct Self : BattleFigure {
    void f4f5a90(int) __asm__("__ZN7Q4f5a909fn_4f5a90Ei");
    void f47d4b0(int) __asm__("__ZN3C7X14cls7_tu_47d4b0Ei");
    void f47d570(int) __asm__("__ZN3C7X14cls7_tu_47d570Ei");
    void f4f5b30(int) __asm__("__ZN6Holder1fEi$51f95caa");
    void f4f5b70(int) __asm__("__ZN6Holder1fEi$147de341");
    int f47d680(int) __asm__("__ZN4Cls712cls7_nonnullEPv");
    void f47d630(int) __asm__("__ZN7T47d63014cls7_tu_47d630Ei");
};
struct Cls7 : Self {
    virtual void vslot11();
};
void Cls7::vslot11()
{LOM_UNSHIFTED("src/eng/47d690_cls7_vslot11_47d690.cpp: view unknown step: V:__ZN4Cls77vslot11Ev:u:53516@src/eng/47d690_cls7_vslot11_47d690.cpp + 0x0 as A:__ZN5G12Sl21unit_get_figure_groupEv:t");
    int t = f4c;
    Ty47 *ty;
    if (t < 0 || t >= g_5cd2f0 || g_5cd2f4 == 0)
        ty = 0;
    else
        ty = (Ty47 *)(g_5cd2f4 + ((lom_ix(t * 1000) - 0) / 1000 * 1104 + 0));
    int a = -1, b = -1, c, d;
    Sub88 *s88 = (Sub88 *)((char *)this + (216));
    G1DImp *s94 = (G1DImp *)((char *)this + (240));
    if (ty == 0) {
        OutputDebugStringA(g_msg_55b110);
        f4f5a90(-1);
        f47d4b0(-1);
        s88->f4b0400(-1);
        s94->fx_set_init(-1, 0, -1);
        return;
    }
    f4f5a90(ty->f522b60());
    f47d4b0(ty->f522c90());
    f47d570(ty->f522de0());
    s88->f4b0400(PF(ty, int, 152));
    ArmyUnit *u = g_state.find_unit(f44, 0);
    if (u == 0) {
        f4f5b30(2);
        f4f5b70(0);
        s88->mount_sprites_set_action(2);
        s88->mount_sprites_set_facing(0);
        s94->fx_set_init(-1, 0, -1);
        f74 = 0;
        on_place();
        return;
    }
    f4f5b30(u->f544);
    f4f5b70(u->facing());
    s88->mount_sprites_set_action(f47d680(u->f544));
    f47d630(u->f544);
    s88->mount_sprites_set_facing(u->facing());
    if (fb8 != 0)
        fb8->imp_player_set_heading(u->facing());
    if (fc0 != 0)
        fc0->imp_player_set_heading(u->facing());
    int k = f48;
    if (k > -1 && k < u->unit_count) {
        ((G12Sl *)(USLOT(u, k)))->army_helper_5284c0(&b, &a, &d, &c);
        s94->fx_set_init(b, a, -1);
        if (PF(this, Obj47 *, 88) != 0)
            PF(this, Obj47 *, 88)->f49cd50(d, c);
        s88->f4b0520(d, c);
    }
    on_place();
}

__asm__(".weak_definition __ZTV4Cls7");
