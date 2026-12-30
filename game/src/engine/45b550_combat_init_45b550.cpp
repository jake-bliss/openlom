extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/gsoff.h"
#include "../../include/lom/uslot.h"
#include "../../include/lom/types/sound_manager.h"
extern "C" void lom_trail(const char *);
extern char g_584ae8[], g_584ca8[], g_5876d0[], enter_exit_progress_filename_proc[], g_5aa1c8[], combat_attacker_army[], combat_defender_army[], g_5ae958[], g_5ae9c4[];
extern SoundManager g_585408;
extern int g_573428, g_587874, g_587878, g_5878f4, g_5878f8, g_583580, g_583584, g_5830ec, g_5830e8;
extern int local_player_record_index, g_5a7d90[], g_5a8078[], g_5a7990, g_5a7994, network_session;
extern float g_586750, g_586754, g_586758, g_58675c;
extern char g_583100;
struct E1O {
    void f4a2e30() __asm__("__ZN4G7Sl7f4a2e30Ev");
    void f4372e0() __asm__("__ZN6G2BNet7f4372e0Ev");
    void path_job_queues_drain() __asm__("__ZN5G4CL221path_job_queues_drainEv");
    float f4a6460() __asm__("__ZN3Map8get_f2e0Ev");
    void f4a8700(short s) __asm__("__lom_abi_89ac0febc5");
    int unit_is_leader() __asm__("__ZN5G12Sl14unit_is_leaderEv");
    int f462be0(int a, int b) __asm__("__ZN7G3GTask2goEii");
    int f421960() __asm__("__ZN4Self16army_total_valueEv");
    void f41d1d0(int a, int b) __asm__("__ZN10GameScript4pushEj9lom_svpay");
    void f4d05e0(unsigned a, int *b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    void f4176d0(int a) __asm__("__ZN7A4176d014army_tu_4176d0Ei");
    void f4ecc90() __asm__("__ZN4G9Bx7f4ecc90Ev");
    void f50ca30(int a) __asm__("__ZN4Self17tsprite_tu_50ca30Ei");
    void f455170() __asm__("__ZN5G2rSl23spell_slot_reset_455170Ev");
    int f44ec80() __asm__("__ZN4City9city_rankEv");
    void f455820(int a) __asm__("__ZN7G3AArmy15army_set_targetEi");
    void f4ef070() __asm__("__ZN4D4Ob16bx_op_set_4ef070Ev");
    void f4a6dd0(int *a, int b, int c) __asm__("__ZN3Map11move_entityEP6Entityii");
    int f4a8b50(int a, int b) __asm__("__ZN3Map9directionEii");
    int f420910(int a, int b) __asm__("__ZN4Self17army_can_step_dirEii");
    void army_exit_site() __asm__("__ZN8G1CArmyC14army_exit_siteEv");
    int sel_get_current_army_id() __asm__("__ZN4G12Z23sel_get_current_army_idEv");
    void f52b6f0(int a, int b) __asm__("__ZN4E4Ms18mark_select_52b6f0Eij");
    void f41fda0() __asm__("__ZN5Ar41f16army_center_viewEv");
    void f504ce0(int a, int b) __asm__("__ZN4E4Sc12view_refreshEii");
    void f42f120(E1O *a, int *b, int *c) __asm__("__ZN8G1DPair217autocalc_test_runEP6G1DVm2PiPv");
    void sound_stop_ambient_loop() __asm__("__ZN9G4CSndObj23sound_stop_ambient_loopEv");
    void music_fade_out() __asm__("__ZN9G4CSndObj14music_fade_outEv");
    void f4f76b0() __asm__("__ZN6Pool7614pool_tu_4f76b0Ev");
    int f406a80(int a, int b) __asm__("__ZN6G1AM6B24player_armies_center_locEii");
    void f51ab30(int a, int b, int c, int d) __asm__("__ZN7E4GBase3v10Eiiii");
    void f4a9f50() __asm__("__ZN4E2Mk9map_marksEv");
    void f4aac90() __asm__("__ZN4G7Mc7f4aac90Ev");
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    void f4bb160(int a) __asm__("__ZN4G8Tn7f4bb160Ei");
    void f519b30(int a) __asm__("__ZN4E4Lt35map_view_project_and_light_verticesEi");
    void f4a6470() __asm__("__ZN3Map14clear_entitiesEv");
    void f48cc70(int a) __asm__("__ZN6G5PktD21packet_init_with_typeEc");
    void f489b70(int *a) __asm__("__ZN10D3Ph489b7015net_packet_sendEP10D3Pk489b70");
};
extern E1O *game_script_vm;
extern int __cdecl f48c130() __asm__("__Z16lock_tick_48c130v");
extern int __cdecl f48c7c0() __asm__("__Z21net_peer_check_48c7c0v");
extern int __cdecl f48cd80() __asm__("__Z21net_reset_host_48cd80v");
extern int __cdecl f48c6a0() __asm__("__Z23net_collect_acks_48c6a0v");
struct E1X {
#ifdef __LP64__
    int w[604];
#else
    int w[0x177];
#endif
    E1X() __asm__("__ZN5ArmyCC1Ev");
    ~E1X() __asm__("__ZN5ArmyCD1Ev");
    void f4117f0(int a) __asm__("__ZN5ArmyH14army_tu_4117f0Ej");
};
struct E1Ga {
#ifndef __LP64__
    int *p(int o) { return (int *)((char *)this + o); }
#endif
    int *f485080(int a, int b) __asm__("__ZN9GameState11lookup_armyEii");
    int *f482ac0(int a, int b) __asm__("__ZN9GameState4findEii");
    void f485670(int *a, int b) __asm__("__ZN9J1G48567017units_load_485670EP10J1Ob485670i");
    void f488640() __asm__("__ZN6G5GsAM18clear_pairs_488640Ev");
    void f4605b0() __asm__("__ZN4E1Sc14scenario_startEv");
    unsigned f460fb0() __asm__("__ZN5G3GGs19players_active_maskEv");
    void f460eb0(int a) __asm__("__ZN5G3HPl25player_mask_update_460eb0Ei");
    void f45d2e0(int a, int b, int c, int d, int e, LOM_VPI f, LOM_VPI g, LOM_VPI h, LOM_VPI i) __asm__("__ZN3GsF19combat_setup_battleEiiPviiPsS1_ll");
    int combat_init(int *a);
};
static void cp(int *d, int *s, int n)
{
    while (n-- > 0) *d++ = *s++;
}
#ifdef __LP64__
extern "C" char *lom_player_at(int);
#define PLR_OFF(i, o) ((int *)(lom_player_at(i) + ((o) - 0x5068)))
#else
#define PLR_OFF(i, o) ((int *)((char *)this + (i) * 0x1d84 + (o)))
#endif
static int *plr(E1Ga *g, int i)
{
    if (i < 0 || 0xf < i) return 0;
#ifdef __LP64__
    return (int *)lom_player_at(i);
#else
    return g->p(i * 0x1d84 + 0x5068);
#endif
}
#ifdef __LP64__
#define p(o) ((int *)((char *)this + (o)))
#endif
int E1Ga::combat_init(int *a)
{
    lom_trail("battle load start");LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as V:__ZN4E1Ga11combat_initEPi:u3:22470@src/eng/45b550_combat_init_45b550.cpp"); LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: V:__ZN4E1Ga11combat_initEPi:t1~48:19171@src/eng/45b550_combat_init_45b550.cpp + 0x0 as V:__ZN4E1Ga11combat_initEPi:t1~59:19171@src/eng/45b550_combat_init_45b550.cpp"); LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: V:__ZN4E1Ga11combat_initEPi:t1~59:19171@src/eng/45b550_combat_init_45b550.cpp + 0x0 as T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp"); LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: V:__ZN4E1Ga11combat_initEPi:t1~59:19171@src/eng/45b550_combat_init_45b550.cpp + 0x0 as V:__ZN5D5Sel27sel_handle_combat_group_keyEi:e:52407@src/eng/5305b0_sel_handle_combat_group_key.cpp"); LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: V:__ZN4E1Ga11combat_initEPi:u2:22407@src/eng/45b550_combat_init_45b550.cpp + 0x0 as A:__ZN4Self17building_get_infoEv:t");
    if (a[0] == (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:103: []: object of unknown layout"), a[2]) || (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:103: []: object of unknown layout"), a[1]) == (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:103: []: object of unknown layout"), a[3])) return 0;
    *p(168932) = 0;
    *p(32116) = 0;
    *p(32120) = 0;
    *p(32124) = 0;
    *p(32128) = -1;
    *p(32244) = 1;
    ((E1O *)g_584ca8)->f4a2e30();
    *p(29340) = 0;
    *p(29344) = 0;
    *p(29348) = 0;
    *p(29352) = -1;
    *p(29356) = 0;
    f48c130();
    g_573428 = (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:117: []: object of unknown layout"), a[6]);
    *p(32144) = 0;
    if ((*(unsigned char *)((LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:119: +: object of unknown layout"), a + 7)) & 1) == 0) {
        ((E1O *)p(168096))->f4372e0();
        ((E1O *)p(166432))->path_job_queues_drain();
    }
    *p(29320) = 0;
    *p(29324) = 0;
    *p(29316) = ( ( { static char lom_h ; if ( ! lom_h ) { lom_h = 1 ; lom_refused ( "src/eng/45b550_combat_init_45b550.cpp:125: []: object of unknown layout" ) ; } } ) , a[2]) ;
    int pb = (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:126: []: object of unknown layout"), a[3]);
    int pa = a[0];
    if (pb < 0) pb = 0xf;
    if ((*(unsigned char *)((LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:129: +: object of unknown layout"), a + 7)) & 1) == 0) {
#ifdef __LP64__
        *(int *)(lom_player_at((LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:131: []: object of unknown layout"), a[1])) + (5920)) |= 8;
        *(int *)(lom_player_at(pb) + (5920)) |= 0x10;
#else
        *p(a[1] * 0x1d84 + 0x6640) |= 8;
        *p(pb * 0x1d84 + 0x6640) |= 0x10;
#endif
    }
    g_5878f4 = g_587874;
    g_5878f8 = g_587878;
    E1O *pv = (E1O *)p(29616);
    *p(292) = g_5a8078[local_player_record_index * 0x100];
    *(float *)p(296) = pv->f4a6460();
    int *t0 = f485080(pa, 0x2f);
    if (t0 == 0) return 0;
    int *q = f482ac0(*p(29316), 1);
    int *t1;
    if ((*(unsigned char *)((LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:147: +: object of unknown layout"), a + 7)) & 1) == 0) {
        t1 = f485080(*p(29316), 0xf);
        if (q != 0) pv->f4a8700((short)q[(20)]);
    } else {
        if (q != 0) f485670(q, 0);
        t1 = f485080(*p(29316), 0x2f);
    }
    E1X x;
    if (t1 == 0) {
        t1 = x.w;
        x.f4117f0(0);
        int *u = f482ac0(*p(29316), 1);
        x.w[(36)] = u[(46)];
        x.w[(14)] = lom_cld(8, &(u[(14)]));
        x.w[(20)] = lom_cld(8, &(u[(20)]));
        x.w[(24)] |= 0x1000000;
    }
    int i = 0;
    t0[(24)] &= 0xfffbffff;
    *p(29328) = 0;
    *p(29332) = 0;
    if (0 < t0[(38)]) {
#ifdef __LP64__
        int *r = (int *)lom_urow(t0, 0);
#else
        int *r = t0 + 0x31;
#endif
        do {
            if (((E1O *)r)->unit_is_leader() != 0) {
                *p(29328) = 1;
                break;
            }
            i++;
#ifdef __LP64__
            r = (int *)lom_urow_step(r, 1);
#else
            r += 0x13;
#endif
        } while (i < t0[(38)]);
    }
    i = 0;
    if (0 < t1[(38)]) {
#ifdef __LP64__
        int *r = (int *)lom_urow(t1, 0);
#else
        int *r = t1 + 0x31;
#endif
        do {
            if (((E1O *)r)->unit_is_leader() != 0) {
                *p(29332) = 1;
                break;
            }
            i++;
#ifdef __LP64__
            r = (int *)lom_urow_step(r, 1);
#else
            r += 0x13;
#endif
        } while (i < t1[(38)]);
    }
#ifdef __LP64__
    *(void **)p(4752) = *(void **)(t0 + ( 546 ));
    *(void **)p(4936) = *(void **)(t0 + ( 592 ));
    lom_army_copy(p(2568), t0, 1);
    lom_cst ( 8 , & ( *p(2656) ) , ( 0) ) ;
    lom_army_copy(p(4984), t1, 1);
    lom_cst ( 8 , & ( *p(5072) ) , ( 0) ) ;
#else
    cp(p(0x660), t0, 0x11);
    *p(0x68c) = 0;
    cp(p(0x6a4), t0 + 0x11, 9);
    cp(p(0x6c8), t0 + 0x1a, 0x16);
    *p(0x720) = t0[0x30];
    for (int k = 0; k < 15; k++) cp(p(0x724 + k * 0x4c), t0 + 0x31 + k * 0x13, 0x13);
    cp(p(0xb98), t0 + 0x14e, 12);
    cp(p(0xbc8), t0 + 0x15a, 9);
    cp(p(0xbec), t0 + 0x163, 8);
    *(char *)p(0xc0c) = (char)t0[0x16b];
    cp(p(0xc10), t0 + 0x16c, 6);
    *(char *)p(0xc28) = (char)t0[0x172];
    *p(0xc2c) = t0[0x173];
    *(char *)p(0xc30) = (char)t0[0x174];
    *p(0xc34) = t0[0x175];
    *(char *)p(0xc38) = (char)t0[0x176];
    cp(p(0xc3c), t1, 0x11);
    *p(0xc68) = 0;
    cp(p(0xc80), t1 + 0x11, 9);
    cp(p(0xca4), t1 + 0x1a, 0x16);
    *p(0xcfc) = t1[0x30];
    for (int m = 0; m < 15; m++) cp(p(0xd00 + m * 0x4c), t1 + 0x31 + m * 0x13, 0x13);
    cp(p(0x1174), t1 + 0x14e, 12);
    cp(p(0x11a4), t1 + 0x15a, 9);
    cp(p(0x11c8), t1 + 0x163, 8);
    *(char *)p(0x11e8) = (char)t1[0x16b];
    cp(p(0x11ec), t1 + 0x16c, 6);
    *(char *)p(0x1204) = (char)t1[0x172];
    *p(0x1208) = t1[0x173];
    *(char *)p(0x120c) = (char)t1[0x174];
    *p(0x1210) = t1[0x175];
    *(char *)p(0x1214) = (char)t1[0x176];
#endif
    int sum = 0;
    i = 0;
    if (0 < t0[(38)]) {
#ifdef __LP64__
        int *r = (int *)lom_urow(t0, 0);
#else
        int *r = t0 + 0x31;
#endif
        do {
            sum += ((E1O *)r)->f462be0(t0[(20)], i);
#ifdef __LP64__
            r = (int *)lom_urow_step(r, 1);
#else
            r += 0x13;
#endif
            i++;
        } while (i < t0[(38)]);
    }
    *p(29300) = sum;
    sum = 0;
    i = 0;
    if (0 < t1[(38)]) {
#ifdef __LP64__
        int *r = (int *)lom_urow(t1, 0);
#else
        int *r = t1 + 0x31;
#endif
        do {
            sum += ((E1O *)r)->f462be0(t1[(20)], i);
#ifdef __LP64__
            r = (int *)lom_urow_step(r, 1);
#else
            r += 0x13;
#endif
            i++;
        } while (i < t1[(38)]);
    }
    *p(29304) = sum;
    *p(29308) = ((E1O *)combat_attacker_army)->f421960();
    *p(29312) = ((E1O *)combat_defender_army)->f421960();
    *p(2560) = lom_cld ( 8 , & ( t0[( 36 )]) ) ;
    *p(2564) = lom_cld ( 8 , & ( t1[( 36 )]) ) ;
    if (*(char *)enter_exit_progress_filename_proc != 0) {
        game_script_vm->f41d1d0(1, -1);
        game_script_vm->f4d05e0(*(unsigned *)enter_exit_progress_filename_proc, *(int **)g_5aa1c8);
    }
    int *pl = plr(this, t0[(36)]);
    g_583580 = pl ? pl[(1481)] : *(int *)0x15dc;
    pl = plr(this, t1[(36)]);
    g_583584 = pl ? pl[(1481)] : *(int *)0x15dc;
    bool go = false;
    if (f48c7c0() != 0 || (*(unsigned char *)((LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:299: +: object of unknown layout"), a + 7)) & 1) != 0) go = true;
    if (!go) return 0;
    f488640();
    *p(168936) = 1;
    int *z = p(168912);
    for (int n = 5; n != 0; n--) {
        z[-5] = 0;
        *z = 0;
        z++;
    }
    int *u2 = f482ac0(*p(29316), 2);
    int *u3 = f482ac0(*p(29316), 3);
    int *u1 = f482ac0(*p(29316), 1);
    ((E1O *)t0)->f4176d0(0);
    if (u2 == 0) {
        if (u3 == 0) {
            if (u1 == 0) {
                g_583100 = 1;
                ((E1O *)p(166608))->f4ecc90();
                ((E1O *)t1)->f4176d0(0);
            } else {
                g_583100 = 3;
                ((E1O *)u1)->f50ca30((LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:321: []: object of unknown layout"), a[7]) & 1);
            }
        } else {
            ((E1O *)p(166608))->f4ecc90();
            g_583100 = 2;
            ((E1O *)p(29416))->f455170();
            lom_cst ( 8 , & ( *p(29512) ) , ( ((E1O *)u3)->f44ec80()) ) ;
            ((E1O *)p(29416))->f455820(u3[( 385 )]);
            lom_cst ( 8 , & ( *p(29504) ) , ( u3[( 50 )]) ) ;
        }
    } else {
        g_583100 = 1;
        ((E1O *)u2)->f4ef070();
    }
    if (t0[(14)] != (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:335: []: object of unknown layout"), a[4])) pv->f4a6dd0(t0, t0[(14)], (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:335: []: object of unknown layout"), a[4]));
    if (t1[(14)] != (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:336: []: object of unknown layout"), a[5])) pv->f4a6dd0(t1, t1[(14)], (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:336: []: object of unknown layout"), a[5]));
    if ((t0[(24)] & 0x1c00000) != 0) {
        int d = pv->f4a8b50(t0[(14)], t1[(14)]);
        unsigned uu = d - 3U & 7;
        lom_cst(8, &(t0[(34)]),  (uu));
        if (((E1O *)t0)->f420910(t0[(14)], uu) == 0) {
            d = pv->f4a8b50(t0[(14)], t1[(14)]);
            lom_cst(8, &(t0[(34)]),  (d + 3U & 7));
        }
        if (((E1O *)t0)->f420910(t0[(14)], t0[(34)]) == 0) {
            d = pv->f4a8b50(t0[(14)], t1[(14)]);
            lom_cst(8, &(t0[(34)]),  (d - 4U & 7));
        }
        ((E1O *)t0)->army_exit_site();
        a[0] = lom_cld(8, &(t0[(20)]));
        (LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:351: []: object of unknown layout"), a[4]) = lom_cld(8, &(t0[(14)]));
    }
    int d2 = pv->f4a8b50(t1[(14)], t0[(14)]);
    lom_cst(8, &(t1[(34)]),  (d2));
    lom_cst(8, &(t0[(34)]),  (d2 - 4U & 7));
    if (g_5a7d90[local_player_record_index * 0x100] == t0[(36)]) {
        int v = t0[(20)];
        E1O *tb = (E1O *)(g_5a7d90 + g_5a7d90[local_player_record_index * 0x100] * 0x100);
        if (tb->sel_get_current_army_id() != v) tb->f52b6f0(v, 0);
    }
    if (g_5a7d90[local_player_record_index * 0x100] == t1[(36)]) {
        int v = t1[(20)];
        E1O *tb = (E1O *)(g_5a7d90 + g_5a7d90[local_player_record_index * 0x100] * 0x100);
        if (tb->sel_get_current_army_id() != v) tb->f52b6f0(v, 0);
    }
    if (g_5a7d90[local_player_record_index * 0x100] == t1[(36)]) {
        g_5830ec = t1[( 14 )] % *p(29812);
        g_5830e8 = t1[( 14 )] / *p(29812);
        ((E1O *)t1)->f41fda0();
        ((E1O *)g_584ae8)->f504ce0(1, 0);
    }
    int e1, e2;
    if (g_5a7d90[local_player_record_index * 0x100] == t1[(36)]) {
        e1 = *p(29312);
        e2 = *p(29308);
    } else {
        e1 = *p(29308);
        e2 = *p(29312);
    }
    g_586754 = e1;
    g_586750 = e2;
    g_586758 = g_586754;
    g_58675c = g_586750;
    if ((*(unsigned char *)((LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp:384: +: object of unknown layout"), a + 7)) & 1) == 0) {
        g_585408.sound_stop_ambient_loop();
        g_585408.music_fade_out();
        f48cd80();
        f4605b0();
        ((E1O *)p(29656))->f4f76b0();
        *p(32220) = 0;
        *p(32180) = f460fb0();
        f460eb0(*p(32168));
        if (g_5a7d90[local_player_record_index * 0x100] != *p(2712) && g_5a7d90[local_player_record_index * 0x100] != *p(5128))
            ((E1O *)g_5876d0)->f51ab30(g_5a7990 / 2, g_5a7994 / 2, 0x140, 0xc0);
        if (g_5a7d90[local_player_record_index * 0x100] == *p(2712)) {
            int r = ((E1O *)g_5ae958)->f406a80(*p(2712), -1);
            ((E1O *)g_5876d0)->f51ab30(r % *(int *)g_5ae9c4, r / *(int *)g_5ae9c4, 0x140, 0xc0);
        }
        if (g_5a7d90[local_player_record_index * 0x100] == *p(5128)) {
            int r = ((E1O *)g_5ae958)->f406a80(*p(5128), -1);
            ((E1O *)g_5876d0)->f51ab30(r % *(int *)g_5ae9c4, r / *(int *)g_5ae9c4, 0x140, 0xc0);
        }
        pv->f4a9f50();
        pv->f4aac90();
        f48c6a0();
        int *pq = plr(this, *p(2560));
        if (pq != 0) {
            int v = pq[(1481)];
            int nv = lom_cld(8, &(network_session)) == 0 ? 1 : ((E1O *)lom_cld(8, &(network_session)))->net_local_computer_id();
            if (v != nv) pq = 0;
            if (pq != 0) {
                int buf[66];
                ((E1O *)buf)->f48cc70(0x3e);
                ((E1O *)g_584ae8)->f489b70(buf);
            }
        }
        int *pp0 = plr(this, *p(2712));
        int *pp1 = plr(this, *p(5128));
        if (pp0 != 0) ((E1O *)pp0)->f4bb160(1);
        if (pp1 != 0) ((E1O *)pp1)->f4bb160(2);
        ((E1O *)g_5876d0)->f519b30(1);
        ((E1O *)g_5ae958)->f4a6470();
        ((E1O *)g_584ae8)->f504ce0(1, 0);
        game_script_vm->f4d05e0(*(unsigned *)p(392), *(int **)p(400));
    } else {
        ((E1O *)p(24328))->f42f120(game_script_vm, t0, t1);
        *p(167720) = 0;
        f45d2e0(t0[(20)], t1[(20)], 1, 0, 0, 0, 0, 0, 0);
    }
    lom_trail("battle map ready");
    return 1;
}
#ifdef __LP64__
#undef p
#endif
