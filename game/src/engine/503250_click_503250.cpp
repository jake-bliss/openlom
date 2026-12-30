#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#ifdef __LP64__
#include "lom_enhanced.h"
int __stdcall ent_id(int a, int b);
#endif
struct E3Ar { void f503040(int) __asm__("__ZN4D1Us8ui_stateEi"); };
struct E3Pq {
    char p[0x50];
    char lom_gap_0[80]; int *q50;
    int q54;
    char p58[0x38];
    char lom_gap_1[20]; int q90;
    char lom_gap_2[4]; char p94[0x10];
    char lom_gap_3[16]; int qa4;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f4d05e0(unsigned, int *) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
};
struct E3Un {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual int v15();
    char p04[0x18 - 4];
    char lom_gap_0[20]; int m18;
    char lom_gap_1[4]; int m1c;
    char lom_gap_2[4]; char p20[8];
    char lom_gap_3[8]; int m28;
    char lom_gap_4[4]; char p2c[4];
    char lom_gap_5[4]; unsigned char m30;
    char p31[0x48 - 0x31];
    char lom_gap_6[24]; int m48;
    char lom_gap_7[4]; char p4c[0x548 - 0x4c];
    char lom_gap_8[776]; int m548;
    char p54c[0x5dc - 0x54c];
    E3Un() __asm__("__ZN5ArmyCC1Ev");
    ~E3Un() __asm__("__ZN5ArmyCD1Ev");
    int f415610(E3Un *) __asm__("__ZN5ArmyH19army_can_merge_withEPS_");
    int f415770(E3Un *) __asm__("__ZN5ArmyH25army_merge_refusal_reasonEPS_");
    void f415170(E3Un *, unsigned) __asm__("__ZN5ArmyU22army_copy_masked_unitsEPS_j");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int f458170() __asm__("__Z16gate_state_not_7v");
    unsigned f407d80() __asm__("__ZN4G1BT22army_flag_bit11_407d80Ev");
    int army_is_prisoner() __asm__("__ZN5G8Ent16army_is_prisonerEv");
    void f41ed80(int) __asm__("__ZN7A41ed8016army_play_speechEi");
    void f4117f0(int) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
char lom_gap_9[64]; };
struct E3Sl {
    char p[0x400];
    E3Un *sel_find_current_army() __asm__("__ZN4G12Z21sel_find_current_armyEv");
    unsigned sel_get_current_unit_mask() __asm__("__ZN5G12Z525sel_get_current_unit_maskEv");
    void sel_select_city(int) __asm__("__ZN5G12Bt15sel_select_cityEi");
    void sel_select_building(int) __asm__("__ZN5G12Bt19sel_select_buildingEi");
    void sel_select_terrain_sprite(int) __asm__("__ZN5G12Bt25sel_select_terrain_spriteEi");
    int f52b640(int) __asm__("__ZN5G12Bt7f52b640Ei");
    void f530440(E3Un *) __asm__("__lom_abi_1c91550b59");
    void f52c0c0(int, int, int, int, int) __asm__("__ZN4E4Gg14sel_group_moveEiiiii");
};
struct E3Tb { E3Un *f482ac0(int, int) __asm__("__ZN9GameState4findEii"); E3Un *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii"); void f487e80(int, int) __asm__("__lom_abi_a23f9b20f4"); void f487dc0(int, int) __asm__("__lom_abi_d38bb25248"); };
struct E3Mp { int f4a6e60(int, int) __asm__("__ZN3Map7find_idEii"); int f4a6180(int, int) __asm__("__ZN10MapX4a618017map_loc_at_screenEii"); };
struct E3Ob { void f4ba870() __asm__("__ZN4G8Ev7f4ba870Ev"); };
struct E3G { void tooltip_hide() __asm__("__ZN5G4CUi12tooltip_hideEv"); };
struct E3Sg { int a; char p[0x3fc]; void f530390() __asm__("__ZN4G12Z7f530390Ev"); };
struct E3Sc {
    char p0[0x23090];
    char lom_gap_0[896]; E3Pq *m23090;
    char p23094[0x232a4 - 0x23094];
    char lom_gap_1[528]; int m232a4;
    E3Sl m232a8[1];
    char pa[0x252e0 - 0x232a8 - 0x400];
    int m252e0;
    char p252e4[0x25644 - 0x252e4];
    char lom_gap_2[336]; E3Tb m25644;
    char p25648[0x25670 - 0x25648];
    char lom_gap_3[7]; unsigned m25670;
    int *m25674;
    char p25678[0x25714 - 0x25678];
    char lom_gap_4[124]; unsigned m25714;
    int *m25718;
    char p2571c[0x29e70 - 0x2571c];
    char lom_gap_5[10996]; E3Mp m29e70;
    void click_503250(int a, int b, int c);
};
extern E3Tb g_5aa12c;
extern int local_player_record_index;
extern int g_5aec24;
extern E3Ob g_5a9ddc;
extern E3G g_5a9e04;
void E3Sc::click_503250(int a, int b, int c)
{
    E3Un lo;
    E3Un *x, *c1, *c2, *c3, *o, *cur;
    int id;
    int have = 0;
    g_5a9e04.tooltip_hide();
    id = m29e70.f4a6e60(a, b);
    E3Un *u1 = g_5aa12c.f482ac0(id, 1);
    g_5aec24 = -1;
    if (u1) g_5aec24 = id;
    E3Tb *tb = &m25644;
    E3Un *u7 = tb->f482ac0(id, 7);
    if (u7) id = lom_cld(8, &(*(int *)((char *)u7 + (136))));
    m252e0 = id;
    x = tb->f485080(id, 0x2f);
    c2 = tb->f482ac0(id, 2);
    c3 = tb->f482ac0(id, 3);
    c1 = tb->f482ac0(id, 1);
    cur = o = m232a8[m232a4].sel_find_current_army();
    if (o) {
        unsigned k = m232a8[m232a4].sel_get_current_unit_mask();
        if (k == 0) k = 0xffffffff;
        o->f415170(&lo, k);
        cur = &lo;
        have = 1;
    }
    if (x == 0) {
        if (c3 != 0) {
            if (cur == 0) { m232a8[m232a4].sel_select_city(id); goto done; }
            if (c3->m1c == cur->m1c && (cur->m30 & 8)) { g_5aa12c.f487dc0(cur->m28, id); goto done; }
            if (c3->m1c != cur->m548 || !(cur->m30 & 8)) goto emit;
            goto pick;
        }
        if (c2 == 0) {
            if (c1 != 0) {
                if (cur == 0) { m232a8[m232a4].sel_select_terrain_sprite(id); goto done; }
                c2 = c1;
                goto chk;
            }
            int r = m29e70.f4a6180(a, b);
            if (cur == 0) goto done;
#ifdef __LP64__
            if (lom_fix(FIX_WALK_X) && (cur->m30 & 8) && ent_id(a, b) == cur->m548) goto pick;
#endif
            if (r == cur->m548 && (cur->m30 & 8)) goto pick;
            goto emit;
        }
        if (cur == 0) { m232a8[m232a4].sel_select_building(id); goto done; }
    chk:
        if (c2->m1c == cur->m1c && (cur->m30 & 8)) { g_5aa12c.f487dc0(cur->m28, id); goto done; }
        if (c2->m1c == cur->m548 && (cur->m30 & 8)) goto pick;
    emit:
        m232a8[m232a4].f52c0c0(a, b, 1, 0, 0);
        goto done;
    }
    if (x->f420620() && x->f458170()) { m252e0 = -1; goto done; }
    if (x == cur || x == o) {
        if ((c2 == 0 || !(c2->m30 & 2)) && (c3 == 0 || !(c3->m30 & 2)) && (c1 == 0 || !(c1->m30 & 2))) {
            if (x->f407d80() == 0 && x->army_is_prisoner() == 0) x->f41ed80(0x17);
            m23090->f4d05e0(m25714, m25718);
        } else {
            ((E3Ar *)&g_584ae8)->f503040(1);
            ((E3Sg *)&g_5a7d90[local_player_record_index])->f530390();
            ((E3Ar *)&g_584ae8)->f503040(0);
        }
        goto done;
    }
    if (cur == 0) {
        if (m232a8[m232a4].f52b640(id)) {
            if (x->f407d80() == 0 && x->army_is_prisoner() == 0) x->f41ed80(0x17);
            m23090->f4d05e0(m25714, m25718);
            g_5a9ddc.f4ba870();
        }
        goto done;
    }
    if (cur->f415610(x) == 0 && x->m48 == ((E3Sg *)&g_5a7d90[local_player_record_index])->a) {
        int t = cur->f415770(x);
        E3Pq *q = m23090;
        if (q->q54 == 0) {
            q->q90 = 3;
            q->f4d4550();
            q->q90 = 0;
            q->qa4 = 0;
        } else {
            int n = q->q54 - 1;
            q->q54 = n;
            lom_cst(8, &(q->q50[(((lom_ix(n * 2) * 4 - -8) / 8 * 16 + -16) / 4)]),  (1));
            lom_cst(8, &(q->q50[(((lom_ix(n * 2 + 1) * 4 - -4) / 8 * 16 + -8) / 4)]),  (t));
        }
        m23090->f4d05e0(m25670, m25674);
    }
    if (cur->v15() == x->v15() && cur->m1c == x->m1c) {
        if (cur->f415610(x)) g_5aa12c.f487e80(cur->m28, x->m28);
        goto done;
    }
    if (x->m1c == cur->m548 && (cur->m30 & 8)) goto pick;
    goto emit;
pick:
    m232a8[m232a4].f530440(cur);
    goto done;
done:
    if (have) lo.f4117f0(0);
}
