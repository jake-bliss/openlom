#include "../../include/lom/unit.h"
extern char eng_dbg_file[];
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/c_g1ds2call.h"
#include "../../include/lom/types/sound_manager.h"
void __stdcall eng_dbg_free(void *, const char *, int, int) __asm__("_lom_storm_SMemFree");
struct E1Vd {
    virtual void *d(int a);
};
struct E1Ln {
    E1Vd *dummy;
    char p[0x3c - 4];
    char lom_gap_0[56]; E1Ln *next;
};
struct __attribute__((aligned(8))) E1Sl : G1DS2Call {
    char p[0x4c];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) E1It {
    char p0[0x28];
    char lom_gap_0[40]; int f28;
    char lom_gap_1[4]; char p2c[4];
    char lom_gap_2[4]; unsigned f30;
    char lom_gap_3[4]; char p34[0x48 - 0x34];
    char lom_gap_4[20]; int f48;
    char lom_gap_5[4]; int f4c;
    char lom_gap_6[4]; char p50[0xc4 - 0x50];
    char lom_gap_7[108]; E1Sl sl[1];
};
struct E1Lp {
    E1It *f4fbe60(E1It *cur, int z) __asm__("__ZN5G10Fl26entity_table_next_of_classEP5G10Fei");
};
struct __attribute__((aligned(8))) E1Ar {
    char p[0x15dc];
    char lom_gap_0[328]; int f15dc;
    char q[0x1d84 - 0x15e0];
char lom_gap_1[500]; };
struct E1Net {
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
    void net_send_file_compressed(int a, int b, int c) __asm__("__ZN6J2Xfer24net_send_file_compressedEiii");
};
struct E1Vm {
    void f4d09a0(int a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
struct E1Mp {
    void f4a85f0() __asm__("__ZN5G7Map7f4a85f0Ev");
    void map_save_level(short a) __asm__("__ZN5G7Map14map_save_levelEi");
    void f4a4b00(int a) __asm__("__ZN3Map11free_arraysEi");
    float f4a6460() __asm__("__ZN3Map8get_f2e0Ev");
    void f4a6400(float a) __asm__("__ZN7M4a640015map_rotate_viewEf");
    void f4a6470() __asm__("__ZN3Map14clear_entitiesEv");
};
struct E1Obj {
    void sound_stop_all_channels() __asm__("__ZN9G4CSndObj23sound_stop_all_channelsEv");
    void sound_release_static_slots() __asm__("__ZN4G4CS26sound_release_static_slotsEv");
    void sound_release_idle_dynamic_slots() __asm__("__ZN9G4CSndObj32sound_release_idle_dynamic_slotsEv");
    void f524230() __asm__("__Z28unit_type_table_release_impsP7G12Pool");
    void f4af530() __asm__("__ZN7T4af53026missile_types_release_impsEv");
    void mount_types_release_imps() __asm__("__ZN4G7Ar24mount_types_release_impsEv");
    void f42e1b0() __asm__("__Z27aura_type_table_free_imagesP8G1DSpTab");
    void f43c2e0() __asm__("__ZN4Self30building_info_list_free_imagesEv");
    void f4f1890() __asm__("__ZN8G10EvArr22imp_release_all_4f1890Ev");
    void f50d110() __asm__("__ZN7T50d11014tsprite_50d110Ev");
    void f519980() __asm__("__ZN5G11Fg25map_view_free_vertex_gridEv");
    void surface_free() __asm__("__ZN4G6Pl12surface_freeEv");
    void f508b00() __asm__("__ZN5G11Rs12tileset_freeEv");
    void f469e80(float a) __asm__("__ZN6G3FLtB21camera_set_rotation_zEf");
    void f469bf0() __asm__("__ZN8G3GLight3updEv");
    void map_view_alloc_vertex_grid() __asm__("__ZN4D2Gr26map_view_alloc_vertex_gridEv");
    void f51ab90() __asm__("__ZN5G11Vw11view_51ab90Ev");
    void f51a8c0(int a, int b) __asm__("__ZN5G11Or33map_view_set_scroll_limit_screensEii");
    void f5000f0(int a) __asm__("__ZN4D5Sc19scene_switch_5000f0Ei");
    void f5047e0(const char *a, const char *b, int c) __asm__("__ZN5G10Sn15win_message_boxEPKcS1_j");
    void f504ce0(int a, int b) __asm__("__ZN4E4Sc12view_refreshEii");
    void f48a340() __asm__("__ZN6G5GsAY22net_replay_msgs_48a340Ev");
};
struct E1Bt {
    char p0[0x658];
    int f658;
    int f65c;
    char p660[0x6a8 - 0x660];
    int f6a8;
    char pa8[0x1];
};
struct __attribute__((aligned(8))) E1Cb {
    char p0[0xa8];
    char lom_gap_0[124]; int fa8;
    float fac;
    char lom_gap_1[4]; char pb0[0x658 - 0xb0];
    char lom_gap_2[808]; int f658;
    int f65c;
    char p660[0x6a8 - 0x660];
    char lom_gap_3[72]; int f6a8;
    char lom_gap_4[4]; char p6ac[0x482c - 0x6ac];
    char lom_gap_5[10128]; E1Mp mp;
    char p482d[0x4838 - 0x482d];
    char lom_gap_6[4]; int f4838;
    char p483c[4];
    int f4840;
    char lom_gap_7[4]; char p4844[4];
    char lom_gap_8[4]; E1Lp lp;
    char p4849[0x4904 - 0x4849];
    char lom_gap_9[100]; E1Obj o4904;
    char p4905[0x5068 - 0x4905];
    char lom_gap_10[420]; E1Ar ar[16];
    char pend[0x230c0 - 0x5068 - 16 * 0x1d84];
    char lom_gap_11[460]; int f230c0;
    char *f453ab0() __asm__("__ZN7G2dGame15game_cmd_453ab0Ev");
    int f483120(const char *s) __asm__("__ZN10J1Ld48312019load_game_from_fileEl");
    void f481610(int a) __asm__("__ZN10E2Gs48161013time_set_viewEi");
    void f461ec0() __asm__("__ZN8G3GWorld20sync_first_live_unitEv");
    void f488660(short a, int b) __asm__("__ZN6G5GsAN15set_pair_488660Ess");
    void f45cdd0() __asm__("__ZN8G3FState21combat_send_state_msgEv");
    int combat_reload();
};
extern SoundManager g_585408;
extern E1Obj g_5cd2ec, spell_missile_type_table, g_5cd328, g_5cd334, g_5cd310, spell_table, g_5cd304, g_5876d0, g_587954, g_584ae8;
extern E1Net *network_session;
extern E1Net g_5cd358;
extern E1Vm *game_script_vm;
extern int g_5a7c64, g_5a7c68;
extern short combat_proc_id;
extern E1Ln *follower_free_list_head;
extern E1Ln *g_5836f4;
extern int g_587874, g_587878, g_5878f4, g_5878f8;
extern char g_555f64[];
extern char g_5575c8[];
int E1Cb::combat_reload()
{
    g_585408.sound_stop_all_channels();
    g_585408.sound_release_static_slots();
    g_585408.sound_release_idle_dynamic_slots();
    for (E1It *it = lp.f4fbe60(0, 0); it != 0; it = lp.f4fbe60(it, 0)) {
        for (int i = 0; i < it->f4c; i++)
            (&it->sl[0])[i].f4286d0(it->f28, i);
    }
    f461ec0();
    int k = f658;
    E1Ar *sel;
    if (k < 0 || k >= 16)
        sel = 0;
    else
        sel = &ar[k];
    if (sel != 0) {
        int want = sel->f15dc;
        int have;
        if (network_session != 0)
            have = network_session->net_local_computer_id();
        else
            have = 1;
        if (want != have)
            sel = 0;
    }
    game_script_vm->f4d09a0(g_5a7c64, LOM_GPAY(g_5a7c68), 0);
    if (sel != 0) {
        int n = 0;
        int other = 0;
        E1It *it = lp.f4fbe60(0, 0);
        while (it != 0 && f230c0 == 0) {
            if ((it->f30 & 0xd00) == 0) {
                if (it->f4c > 0) {
                    int c = it->f4c;
                    do {
                        if (it->f48 == f6a8)
                            n++;
                        else
                            other++;
                    } while (--c);
                }
            }
            it = lp.f4fbe60(it, 0);
        }
        if (n > 0)
            f230c0 = 1;
        mp.f4a85f0();
        mp.map_save_level(combat_proc_id);
        f488660(combat_proc_id, f230c0 != 0);
    }
    g_584ae8.f51a8c0(0, 0);
    f481610(fa8);
    g_5cd2ec.f524230();
    spell_missile_type_table.f4af530();
    g_5cd328.mount_types_release_imps();
    g_5cd334.f42e1b0();
    g_5cd310.f43c2e0();
    spell_table.f4f1890();
    g_5cd304.f50d110();
    while (follower_free_list_head != 0) {
        E1Ln *p = follower_free_list_head;
        follower_free_list_head = follower_free_list_head->next;
        if (p != 0)
            ((E1Vd *)p)->d(1);
    }
    follower_free_list_head = 0;
    while (g_5836f4 != 0) {
        E1Ln *p = g_5836f4;
        g_5836f4 = g_5836f4->next;
        void *r;
        if (p != 0)
            r = ((E1Vd *)p)->d(0);
        else
            r = 0;
        if (r != 0)
            eng_dbg_free(r, eng_dbg_file, 0x3eb, 0);
    }
    g_5836f4 = 0;
    g_5876d0.f519980();
    g_587954.surface_free();
    E1Mp *m = &mp;
    m->f4a4b00(1);
    o4904.f508b00();
    if (f483120(f453ab0()) == 0) {
        g_584ae8.f5047e0(g_5575c8, g_555f64, 0);
        return 0;
    }
    f4838 = 0x3f800000;
    float t = m->f4a6460();
    m->f4a6400(fac - t);
    g_5876d0.f469e80(fac);
    g_5876d0.f469bf0();
    g_5876d0.map_view_alloc_vertex_grid();
    f4840 = 1;
    g_584ae8.f5000f0(fa8);
    g_587874 = g_5878f4;
    g_587878 = g_5878f8;
    g_5876d0.f51ab90();
    m->f4a6470();
    g_584ae8.f504ce0(1, 0);
    g_584ae8.f48a340();
    if (sel != 0) {
        g_5cd358.net_send_file_compressed(0x53, 0, -1);
        f45cdd0();
    }
    f658 = -1;
    f65c = -1;
    return 1;
}
