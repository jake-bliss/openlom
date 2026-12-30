extern "C" void *memcpy(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/types/script_push.h"
extern char game_script_vm[];
extern char g_5a7c4c[];
extern char g_5a7c50[];
extern char knockout_prisoner_callback[];
extern char g_5a7cf0[];
extern char g_5aa12c[];
extern char combat_attacker_army[];
extern char g_5ab920[];
extern char g_5ab948[];
extern char g_5ab94c[];
extern char g_5ab964[];
extern char g_5ab968[];
extern char g_5ab96c[];
extern char g_5ab970[];
extern char g_5ab974[];
extern char g_5ab978[];
extern char g_5ab97c[];
extern char g_5ab980[];
extern char g_5ab984[];
extern char g_5ab988[];
extern char g_5ab9e0[];
extern char g_5ab9e4[];
extern char g_5abe58[];
extern char g_5abe5c[];
extern char g_5abe60[];
extern char g_5abe64[];
extern char g_5abe68[];
extern char g_5abe6c[];
extern char g_5abe70[];
extern char g_5abe74[];
extern char g_5abe78[];
extern char g_5abe7c[];
extern char g_5abe80[];
extern char g_5abe84[];
extern char g_5abe88[];
extern char g_5abeac[];
extern char g_5abeb0[];
extern char g_5abeb4[];
extern char g_5abeb8[];
extern char g_5abebc[];
extern char g_5abec0[];
extern char g_5abec4[];
extern char g_5abec8[];
extern char g_5abecc[];
extern char g_5abed0[];
extern char g_5abed4[];
extern char g_5abed8[];
extern char g_5abedc[];
extern char g_5abee0[];
extern char g_5abee4[];
extern char g_5abee8[];
extern char g_5abeec[];
extern char g_5abef0[];
extern char g_5abef4[];
extern char g_5abef8[];
struct E2Uv : GameScript {
    void f404ab0(int c) __asm__("__ZN10GameScript11raise_errorEi");
    void f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct E2Ug {
    void f4117f0(int a) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
    void f411760() __asm__("__ZN5ArmyH14army_tu_411760Ev");
    int f416a30() __asm__("__ZN5ArmyH14army_tu_416a30Ev");
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    void f4176d0(int a) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    void f483be0(int *p) __asm__("__ZN5G5GsG17map_delete_entityEP4G5VE");
    void f419d00(int *p) __asm__("__ZN6ArmyCp18army_copy_snapshotEPKS_");
};
struct E2Cs {
    int *f482ac0(int id, int z) __asm__("__ZN9GameState4findEii");
    int *f485080(int id, int m) __asm__("__ZN9GameState11lookup_armyEii");
};
struct __attribute__((aligned(8))) E2W11 { int a[0x11]; char lom_gap_0[68]; };
struct __attribute__((aligned(8))) E2W16 { int a[0x16]; char lom_gap_0[88]; };
struct __attribute__((aligned(8))) E2W13 { int a[0x13]; char lom_gap_0[44]; };
struct __attribute__((aligned(8))) E2W9 { int a[9]; char lom_gap_0[36]; };
struct E2W3 { int a[3]; };
#define E2G(o) (*(int *)((int)&g_5aa12c + (o)))
struct E2Cl : E2Cs {
    int cm_load_unit(int *q);
};
int E2Cl::cm_load_unit(int *q)
{LOM_UNSHIFTED("src/eng/4c1ed0_cm_load_unit_4c1ed0.cpp: view parted flow: V:__ZN4E2Cl12cm_load_unitEPi:p:14364@src/eng/4c1ed0_cm_load_unit_4c1ed0.cpp + 0x0 as T:T47cb00@src/eng/47cb00_cls7_tu_47cb00.cpp"); LOM_UNSHIFTED("src/eng/4c1ed0_cm_load_unit_4c1ed0.cpp: view unknown step: V:__ZN4E2Cl12cm_load_unitEPi:p:14364@src/eng/4c1ed0_cm_load_unit_4c1ed0.cpp + 0x0 as T:E2W13@src/eng/4c1ed0_cm_load_unit_4c1ed0.cpp");
    int *p = f482ac0(*q, 0);
    if (p == 0)
        return 0;
    int k = p[(592)];
    char *t = (char *)this;
    ((E2Ug *)(t + (2568)))->f4117f0(0);
    ((E2Ug *)(t + (4984)))->f4117f0(0);
    ((E2Ug *)(t + (12232)))->f4117f0(0);
    ((E2Ug *)(t + (14648)))->f4117f0(0);
    ((E2Ug *)(t + (17064)))->f4117f0(0);
    ((E2Ug *)(t + (19480)))->f4117f0(0);
    ((E2Ug *)(t + (7400)))->f411760();
    ((E2Ug *)(t + (9816)))->f411760();
    lom_cst(8, &(*(int *)(t + (7480))),  (-6));
    lom_cst(8, &(*(int *)(t + (2648))),  (-1));
    lom_cst(8, &(*(int *)(t + (12312))),  (-1));
    lom_cst(8, &(*(int *)(t + (17144))),  (-1));
    lom_cst(8, &(*(int *)(t + (5064))),  (-1));
    lom_cst(8, &(*(int *)(t + (14728))),  (-1));
    lom_cst(8, &(*(int *)(t + (19560))),  (-1));
    lom_cst(8, &(*(int *)(t + (9896))),  (-7));
    lom_cst(8, &(p[(36)]),  (p[(595)]));
    int r = ((E2Ug *)p)->f416a30();
    int w = p[(36)];
    *(E2W11 *)&g_5ab920 = *(E2W11 *)p;
    *(void **)&g_5ab94c = nullptr;
    *(int *)&g_5ab964 = lom_cld(8, &(p[(34)]));
    *(int *)&g_5ab968 = lom_cld(8, &(p[(36)]));
    *(int *)&g_5ab96c = lom_cld(8, &(p[(38)]));
    *(int *)&g_5ab970 = lom_cld(8, &(p[(40)]));
    *(int *)&g_5ab974 = lom_cld(8, &(p[(42)]));
    *(int *)&g_5ab978 = lom_cld(8, &(p[(44)]));
    *(int *)&g_5ab97c = p[(46)];
    *(int *)&g_5ab980 = p[(47)];
    *(int *)&g_5ab984 = p[(48)];
    *(E2W16 *)&g_5ab988 = *(E2W16 *)(p + (50));
    *(int *)&g_5ab9e0 = p[(94)];
    int i = 15;
    char *dp = (char *)&g_5ab9e4;
    do {
        *(E2W13 *)dp = *(E2W13 *)((char *)p + (dp - (char *)&g_5ab920));
        dp += (120);
    } while (--i != 0);
    *(int *)&g_5abe58 = lom_cld(8, &(p[(546)]));
    *(int *)&g_5abe5c = p[(548)];
    *(int *)&g_5abe60 = p[(549)];
    *(int *)&g_5abe64 = p[(550)];
    *(int *)&g_5abe68 = p[(551)];
    *(int *)&g_5abe6c = p[(552)];
    *(int *)&g_5abe70 = p[(553)];
    *(int *)&g_5abe74 = p[(554)];
    *(int *)&g_5abe78 = p[(555)];
    int *pp = p + (556);
    *(void **)&g_5abe7c = *(void **)&pp[0];
    *(void **)&g_5abe80 = *(void **)&pp[(2)];
    *(void **)&g_5abe84 = *(void **)&pp[(4)];
    *(E2W9 *)&g_5abe88 = *(E2W9 *)(p + (562));
    *(void **)&g_5abeac = *(void **)&p[(580)];
    *(int *)&g_5abeb0 = p[(582)];
    *(int *)&g_5abeb4 = p[(583)];
    *(void **)&g_5abeb8 = *(void **)&p[(584)];
    *(int *)&g_5abebc = p[(586)];
    *(int *)&g_5abec0 = p[(587)];
    *(int *)&g_5abec4 = p[(588)];
    *(int *)&g_5abec8 = p[(589)];
    *(char *)&g_5abecc = *(char *)(p + (590));
    *(int *)&g_5abed0 = lom_cld(8, &(p[(592)]));
    *(int *)&g_5abed4 = p[(594)];
    *(int *)&g_5abed8 = p[(595)];
    *(int *)&g_5abedc = p[(596)];
    *(int *)&g_5abee0 = p[(597)];
    *(int *)&g_5abee4 = p[(598)];
    *(char *)&g_5abee8 = *(char *)(p + (599));
    *(int *)&g_5abeec = p[(600)];
    *(char *)&g_5abef0 = *(char *)(p + (601));
    *(int *)&g_5abef4 = p[(602)];
    *(char *)&g_5abef8 = *(char *)(p + (603));
    *(int *)&g_5ab948 = -7;
    ((E2Ug *)p)->f4117f0(0);
    if ((p[(24)] & 0x1c00000) != 0)
        ((E2Ug *)p)->army_exit_site();
    ((E2Ug *)p)->f4176d0(0);
    ((E2Ug *)&g_5aa12c)->f483be0(p);
    int *e = f485080(k, 0x2f);
    if (e != 0) {
        ((E2Ug *)&combat_attacker_army)->f419d00(e);
        if ((LOM_UNSHIFTED("src/eng/4c1ed0_cm_load_unit_4c1ed0.cpp:187: []: object of unknown layout"), q[1]) == 0x25) {
            int v = e[(20)];
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (v))) {} else { vm->f404ab0(3); } }
            int v2 = q[0];
            { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (v2))) {} else { vm->f404ab0(3); } }
            (*(E2Uv **)&game_script_vm)->f4d05e0(*(int *)&knockout_prisoner_callback, LOM_GPAY(*(int *)&g_5a7cf0));
        }
    }
    if (r != 0 && w >= 0 && w <= 7) {
        int v3 = w;
        { E2Uv *vm = *(E2Uv **)&game_script_vm; if (lom_script_push_int(vm, 1, (v3))) {} else { vm->f404ab0(3); } }
        (*(E2Uv **)&game_script_vm)->f4d05e0(*(int *)&g_5a7c4c, LOM_GPAY(*(int *)&g_5a7c50));
    }
    return 1;
}
