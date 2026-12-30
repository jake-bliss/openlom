#include "../../include/lom/unit.h"
#include "../../include/lom/game/files/file_windows.h"
#include "../../include/lom/types/c_g7lv.h"
#include "../../include/lom/types/c_g5pkf.h"
struct __attribute__((aligned(8))) N8Ns {
    char p00[0xd8];
    char lom_gap_0[16]; int fd8;
    char pdc[0x100 - 0xdc];
    int f100;
    char p104[0x390 - 0x104];
    int f390;
    int net_local_computer_id() __asm__("__ZN3G8N21net_local_computer_idEv");
};
struct N8Cs {
    void f484090(void *) __asm__("__ZN5G5GsQ20net_all_ready_484090El");
    void f405440(void *) __asm__("__ZN5G1AGs18army_apply_commandEPi");
    void f40af20(void *) __asm__("__ZN4G1BT24army_apply_command_batchEPh");
    void f40c940(void *) __asm__("__lom_abi_8013e7caad");
    void f40f0b0(void *) __asm__("__lom_abi_50c1d43571");
    void f411220(void *) __asm__("__ZN11G1CGs41122024callback_message_receiveEPi");
    void f41c510(void *) __asm__("__lom_abi_0395bf53a9");
    void f41cad0(void *) __asm__("__lom_abi_4593665327");
    void f41e0d0(void *) __asm__("__lom_abi_83988c2113");
    void f41e250(void *) __asm__("__ZN4Self14army_tu_41e250EP3Msg");
    void f41ea80(void *) __asm__("__lom_abi_5d34fee274");
    void f41f810(void *) __asm__("__lom_abi_cb5517edd4");
    void f4223f0(void *) __asm__("__ZN4Self14army_tu_4223f0EP3Msg");
    void f424580(void *) __asm__("__ZN5G1CGS7f424580EPi");
    void f427610(void *) __asm__("__lom_abi_6b70fe27e7");
    void f4295d0(void *) __asm__("__ZN6G1DGs433army_transfer_art_dispatch_4295d0EPi");
    void f429620(void *) __asm__("__lom_abi_2095f54c5c");
    void f429810(void *) __asm__("__lom_abi_5543ad6b46");
    void f431a60(void *) __asm__("__ZN4E1Gm9trade_netEP4E1St");
    void f43c4e0(void *) __asm__("__ZN4Self14bldg_tu_43c4e0EPi");
    void f43dcf0(void *) __asm__("__ZN4Self27net_handle_destroy_buildingEPi");
    void f440c80(void *) __asm__("__ZN4Self28net_handle_set_building_dataEPi");
    void f449b10(void *) __asm__("__ZN4G2rW30net_handle_do_special_buildingEPi");
    void f44ecd0(void *) __asm__("__ZN4Self22net_handle_add_capitolEPi");
    void f44f280(void *) __asm__("__ZN7T44f28028net_handle_set_city_buildingEPi");
    void f44f440(void *) __asm__("__ZN7T44f44033net_handle_set_city_building_dataEPi");
    void f44f4e0(void *) __asm__("__ZN7T44f4e023net_handle_destroy_cityEPi");
    void f44f510(void *) __asm__("__ZN7T44f51014city_tu_44f510EPi");
    void net_handle_hire_unit(void *) __asm__("__ZN3GsQ20net_handle_hire_unitEP4ReqF");
    void f4511a0(void *) __asm__("__ZN7T4511a024net_handle_set_city_nameEPc");
    void f4512b0(void *) __asm__("__ZN7T4512b024net_handle_set_city_dataEPi");
    void f451e10(void *) __asm__("__lom_abi_07cf660aaf");
    void f45b550(void *) __asm__("__ZN4E1Ga11combat_initEPi");
    void f45c830(void *) __asm__("__ZN6G3DBeg19combat_begin_45c830El");
    void f45cf70(void *) __asm__("__ZN6G3DBg223combat_on_setup_messageEPi");
    void f461020(void *) __asm__("__ZN5G3GPl19player_mask_messageEPi");
    void f47c610(void *) __asm__("__ZN6G4CCom7f47c610EPi");
    void net_on_add_unit(void *) __asm__("__ZN4G5Gs15net_on_add_unitEPi");
    void f480620(void *) __asm__("__ZN4G5Gs7f480620EPi");
    void f480650(void *) __asm__("__ZN4G5Gs7f480650EPi");
    void f480680(void *) __asm__("__ZN4G5Gs7f480680EPi");
    void f4808e0(void *) __asm__("__ZN4E2Cl9unit_syncEPi");
    void net_on_stop_army(void *) __asm__("__ZN4G5Gs16net_on_stop_armyEPi");
    void net_on_end_turn(void *) __asm__("__ZN4G5Gs15net_on_end_turnEPi");
    void f481a10(int) __asm__("__ZN5G5Gs620time_set_tick_481a10Ei");
    void f482800(void *) __asm__("__ZN6G5Gs1121net_xfer_start_482800EPc");
    void f482830(void *) __asm__("__ZN5G5GsB19net_xfer_cmd_482830EPi");
    void f4829b0(void *) __asm__("__ZN5G5GsD21net_set_player_4829b0EPi");
    void f483e70(void *) __asm__("__ZN5G5GsN17net_resync_483e70EPj");
    void f483f30(void *) __asm__("__ZN5G5GsP19net_xfer_ack_483f30EPi");
    void f484030(void *) __asm__("__lom_abi_0381159ccf");
    void f4842b0(void *) __asm__("__ZN5G5GsS21net_reset_turn_4842b0EPi");
    void f484360(void *) __asm__("__ZN5G5GsT21net_apply_turn_484360EPi");
    void f4843b0(void *) __asm__("__lom_abi_6cb05caf9a");
    void f487d50(void *) __asm__("__lom_abi_373a9ab7f1");
    void f487e10(void *) __asm__("__lom_abi_adb8497d3f");
    void combat_spells_used_apply_packet(void *) __asm__("__ZN4G7Gs31combat_spells_used_apply_packetEPc");
    void f4ad840(void *) __asm__("__ZN7T4ad84014cls9_tu_4ad840El");
    void f4b2390(void *) __asm__("__ZN4G7Cp7f4b2390EP5G7Blk");
    void net_receive_chat(void *) __asm__("__ZN4G7Cp16net_receive_chatEPi");
    void f4b8e80(void *) __asm__("__ZN4G8Cn7f4b8e80EPi");
    void f4b9210(void *) __asm__("__ZN4G8Cn7f4b9210EPi");
    void f4b9250(void *) __asm__("__lom_abi_62938ccd82");
    void f4b94f0(void *) __asm__("__lom_abi_199bae6d5a");
    void f4bbd00(void *) __asm__("__ZN10E2Gs4bbd0023player_apply_set_leaderEPi");
    void player_apply_set_data(void *) __asm__("__ZN5G8Gst21player_apply_set_dataEPi");
    void player_apply_set_name(void *) __asm__("__ZN5G8Gst21player_apply_set_nameEPi");
    void f4c1180(void *) __asm__("__ZN10E2Gs4c118014unit_push_infoEPi");
    void f4c13a0(void *) __asm__("__ZN4E2Cl10cm_vm_linkEPi");
    void army_apply_stealth_mode(void *) __asm__("__ZN5G8Gst23army_apply_stealth_modeEPi");
    void f4c1ed0(void *) __asm__("__ZN4E2Cl12cm_load_unitEPi");
    void f4c25a0(void *) __asm__("__ZN4E2Cl13cm_load_unit2EPi");
    void f4c2c80(void *) __asm__("__lom_abi_2581147b3d");
    void scenario_apply_select(void *) __asm__("__ZN4G9St21scenario_apply_selectEPi");
    void f4ecdd0(void *) __asm__("__lom_abi_2de1978680");
    void f4ed170(void *) __asm__("__ZN4G9Gm7f4ed170EPi");
    void f4f0910(void *) __asm__("__ZN3GS414cls4_tu_4f0910EPK4Arg4");
    void f5072f0(void *) __asm__("__ZN5G11Lb23army_toggle_detect_modeEPi");
    void f507b60(void *) __asm__("__ZN4D5Th23army_apply_thief_resultEPi");
    void f508a60(void *) __asm__("__lom_abi_4ead7cf396");
    void f50d830(void *) __asm__("__ZN7T50d83028net_apply_add_terrain_spriteEP7P50d830");
    void f50de90(void *) __asm__("__ZN7T50de9014tsprite_50de90EPi");
    void f527920(void *) __asm__("__ZN4G12Q7f527920EPi");
    void f5303f0(void *) __asm__("__ZN5G12Cb7f5303f0EPi");
    void f530470(void *) __asm__("__lom_abi_478e9244e2");
};
struct N8Cs2 {
    void f4a59d0(int, int, int) __asm__("__lom_abi_56bb3e3c86");
    void f4a5cb0(int, int, int) __asm__("__ZN5Mp4a515map_set_terrainEiii");
    void f4a6200(int, int, int) __asm__("__lom_abi_bc16d5bef2");
    void f4a6490(int, int) __asm__("__ZN3Map9fn_4a6490Eii");
};
struct N8Nt {
    void net_post_checksum_packet(int, int) __asm__("__ZN4G7Bb24net_post_checksum_packetEii");
    void net_handle_checksum_packet(void *) __asm__("__ZN2Cn26net_handle_checksum_packetEP3Msg");
};
void f48cdb0() __asm__("__Z15net_frame_resetv");
void f51bc30() __asm__("__Z7op_noopP10GameScript");
extern N8Ns *network_session;
extern int app_quit_flag;
extern int g_584c18;
extern int g_55b578;
extern int net_tick;
extern int g_58357c;
extern N8Cs g_5aa12c;
extern N8Nt g_5cd358;
struct N8Pk : G5PkF {
    int id;
    unsigned char op;
    char p05[0x15 - 5];
    int net_packet_handle();
};
#define N8P ((void *)((char *)this + 0x15))
#define N8I(o) (*(int *)((char *)this + (o)))
#define N8CS2 ((N8Cs2 *)((char *)&g_5aa12c + 0x482c))
#define N8LV ((G7Lv *)((char *)&g_5aa12c + 0x520))
static inline int n8_gate(N8Ns *n)
{
    if (n == 0 || n->f100 < 2 || n->f390 == n->net_local_computer_id())
        return 1;
    return n->fd8;
}
int N8Pk::net_packet_handle()
{
    N8Ns *n;
    if (app_quit_flag == 0) {
        net_packet_timing_block();
        n = network_session;
        if (n != 0 && n->f100 >= 2)
            n->net_local_computer_id();
        n = network_session;
        switch (op) {
        case 0x1:
            if (n8_gate(n))
                ((N8Cs2 *)((char *)&g_5aa12c + (29616)))->f4a59d0((*(int *)((char *)this + (0x15))), (*(int *)((char *)this + (0x19))), (*(int *)((char *)this + (0x1d))));
            break;
        case 0x2:
            if (n8_gate(n))
                ((N8Cs2 *)((char *)&g_5aa12c + (29616)))->f4a5cb0((*(int *)((char *)this + (0x15))), (*(int *)((char *)this + (0x19))), (*(int *)((char *)this + (0x1d))));
            break;
        case 0x3:
            if (n8_gate(n))
                g_5aa12c.net_on_add_unit(N8P);
            break;
        case 0x4:
            if (n8_gate(n))
                g_5aa12c.f480620(N8P);
            break;
        case 0x5:
            if (n8_gate(n))
                g_5aa12c.f480650(N8P);
            break;
        case 0x6:
            if (n8_gate(n))
                g_5aa12c.f480680(N8P);
            break;
        case 0x7:
            if (n8_gate(n))
                g_5aa12c.f41e0d0(N8P);
            break;
        case 0x8:
            if (n8_gate(n))
                g_5aa12c.f4c1ed0(N8P);
            break;
        case 0x9:
            if (n8_gate(n))
                g_5aa12c.f4c25a0(N8P);
            break;
        case 0xa:
            if (n8_gate(n))
                g_5aa12c.f41e250(N8P);
            break;
        case 0xb:
            if (n8_gate(n))
                g_5aa12c.f527920(N8P);
            break;
        case 0xc:
            if (n8_gate(n))
                g_5aa12c.f4ecdd0(N8P);
            break;
        case 0xd:
            if (n8_gate(n))
                g_5aa12c.f4808e0(N8P);
            break;
        case 0xe:
            if (n8_gate(n))
                g_5aa12c.f47c610(N8P);
            break;
        case 0xf:
            if (n8_gate(n))
                g_5aa12c.f424580(N8P);
            break;
        case 0x10:
            if (n8_gate(n))
                g_5aa12c.net_on_stop_army(N8P);
            break;
        case 0x11:
            if (n8_gate(n))
                g_5aa12c.army_apply_stealth_mode(N8P);
            break;
        case 0x12:
            if (n8_gate(n))
                g_5aa12c.f5072f0(N8P);
            break;
        case 0x13:
            if (n8_gate(n))
                g_5aa12c.f507b60(N8P);
            break;
        case 0x14:
            if (n8_gate(n))
                g_5aa12c.f508a60(N8P);
            break;
        case 0x15:
            if (n8_gate(n))
                g_5aa12c.f4c13a0(N8P);
            break;
        case 0x16:
            if (n8_gate(n))
                g_5aa12c.f4c2c80(N8P);
            break;
        case 0x17:
            if (n8_gate(n))
                g_5aa12c.f4c1180(N8P);
            break;
        case 0x18:
            if (n8_gate(n))
                g_5aa12c.net_on_end_turn(N8P);
            break;
        case 0x19:
            if (n8_gate(n))
                g_5aa12c.f50d830(N8P);
            break;
        case 0x1a:
            if (n8_gate(n))
                g_5aa12c.f50de90(N8P);
            break;
        case 0x1b:
            if (n8_gate(n))
                g_5aa12c.f4f0910(N8P);
            break;
        case 0x1c:
            if (n8_gate(n))
                g_5aa12c.f4295d0(N8P);
            break;
        case 0x1d:
            if (n8_gate(n))
                g_5aa12c.f429620(N8P);
            break;
        case 0x1e:
            if (n8_gate(n))
                g_5aa12c.f429810(N8P);
            break;
        case 0x1f:
            g_5aa12c.f482800(N8P);
            break;
        case 0x20:
            g_5aa12c.f482830(N8P);
            break;
        case 0x21:
            g_5aa12c.f4829b0(N8P);
            break;
        case 0x23:
            if (n8_gate(n))
                ((N8Cs2 *)((char *)&g_5aa12c + (29616)))->f4a6200((*(int *)((char *)this + (0x15))), (*(int *)((char *)this + (0x19))), (*(int *)((char *)this + (0x1d))));
            break;
        case 0x24:
            if (n8_gate(n))
                ((N8Cs2 *)((char *)&g_5aa12c + (29616)))->f4a6490((*(int *)((char *)this + (0x15))), (*(int *)((char *)this + (0x19))));
            break;
        case 0x25:
            if (n8_gate(n))
                g_5aa12c.f44ecd0(N8P);
            break;
        case 0x26:
            if (n8_gate(n))
                g_5aa12c.f43c4e0(N8P);
            break;
        case 0x27:
            if (n8_gate(n))
                g_5aa12c.net_handle_hire_unit(N8P);
            break;
        case 0x28:
            g_5aa12c.f427610(N8P);
            break;
        case 0x29:
            if (n8_gate(n))
                g_5aa12c.f451e10(N8P);
            break;
        case 0x2a:
            if (n8_gate(n))
                g_5aa12c.player_apply_set_data(N8P);
            break;
        case 0x2b:
            if (n8_gate(n))
                g_5aa12c.f44f280(N8P);
            break;
        case 0x2c:
            if (n8_gate(n))
                g_5aa12c.f44f440(N8P);
            break;
        case 0x2d:
            if (n8_gate(n))
                g_5aa12c.f44f4e0(N8P);
            break;
        case 0x2e:
            if (n8_gate(n))
                g_5aa12c.f43dcf0(N8P);
            break;
        case 0x2f:
            if (n8_gate(n))
                g_5aa12c.f449b10(N8P);
            break;
        case 0x30:
            if (n8_gate(n))
                g_5aa12c.f44f510(N8P);
            break;
        case 0x31:
            if (n8_gate(n))
                g_5aa12c.f45b550(N8P);
            break;
        case 0x32:
            if (n8_gate(n))
                g_5aa12c.f45cf70(N8P);
            break;
        case 0x33:
            if (n8_gate(n))
                g_5aa12c.combat_spells_used_apply_packet(N8P);
            break;
        case 0x34:
            if (n8_gate(n))
                g_5aa12c.f41c510(N8P);
            break;
        case 0x35:
            if (n8_gate(n))
                g_5aa12c.f41cad0(N8P);
            break;
        case 0x36:
            if (n8_gate(n))
                g_5aa12c.f4512b0(N8P);
            break;
        case 0x37:
            if (n8_gate(n))
                g_5aa12c.f4511a0(N8P);
            break;
        case 0x38:
            if (n8_gate(n))
                g_5aa12c.f440c80(N8P);
            break;
        case 0x39:
            if (n8_gate(n))
                g_5aa12c.f431a60(N8P);
            break;
        case 0x3a:
            if (n8_gate(n))
                g_5aa12c.f45c830(N8P);
            break;
        case 0x3b:
            if (n8_gate(n))
                g_5aa12c.f41f810(N8P);
            break;
        case 0x3c:
            if (n8_gate(n))
                g_5aa12c.f41ea80(N8P);
            break;
        case 0x3e:
            if (n8_gate(n))
                f48cdb0();
            break;
        case 0x3f:
            if (n8_gate(n))
                f51bc30();
            break;
        case 0x40:
            if (n8_gate(n))
                f51bc30();
            break;
        case 0x41:
            if (n8_gate(n))
                g_5aa12c.f461020(N8P);
            break;
        case 0x42:
            g_5aa12c.f481a10(N8I(0x15));
            break;
        case 0x43:
            if (n8_gate(n))
                g_5aa12c.f4ad840(N8P);
            break;
        case 0x44:
            if (n8_gate(n))
                g_5aa12c.f405440(N8P);
            break;
        case 0x45:
            if (n8_gate(n))
                g_5aa12c.f40af20(N8P);
            break;
        case 0x46:
            if (n8_gate(n))
                g_5aa12c.f4ed170(N8P);
            break;
        case 0x47:
            if (n8_gate(n))
                g_5aa12c.f4bbd00(N8P);
            break;
        case 0x48:
            if (n8_gate(n))
                g_5aa12c.f4b9210(N8P);
            break;
        case 0x49:
            if (n8_gate(n))
                g_5aa12c.f4b9250(N8P);
            break;
        case 0x4b:
            g_5aa12c.scenario_apply_select(N8P);
            break;
        case 0x4c:
            g_5aa12c.f4842b0(N8P);
            break;
        case 0x4d:
            if (n8_gate(n))
                g_5aa12c.player_apply_set_name(N8P);
            break;
        case 0x4e:
            if (n8_gate(n))
                g_5aa12c.f4b8e80(N8P);
            break;
        case 0x4f:
            if (n8_gate(n))
                g_5aa12c.f4b94f0(N8P);
            break;
        case 0x50:
            if (g_55b578 + N8I(0x19) < net_tick)
                g_58357c = (net_tick - N8I(0x19)) * 2;
            break;
        case 0x51:
            g_5aa12c.f484360(N8P);
            break;
        case 0x52:
            g_5aa12c.f4843b0(N8P);
            break;
        case 0x53:
            if (n8_gate(n))
                g_5aa12c.net_receive_chat(N8P);
            break;
        case 0x54:
            if (n8_gate(n))
                g_5aa12c.f5303f0(N8P);
            break;
        case 0x55:
            if (n8_gate(n))
                g_5aa12c.f530470(N8P);
            break;
        case 0x56:
            if (n8_gate(n))
                g_5aa12c.f487d50(N8P);
            break;
        case 0x57:
            if (n8_gate(n))
                g_5aa12c.f487e10(N8P);
            break;
        case 0x58:
            if (n8_gate(n))
                g_5aa12c.f4223f0(N8P);
            break;
        case 0x59:
            if (n8_gate(n))
                g_5aa12c.f4b2390(N8P);
            break;
        case 0x5a:
            if (n8_gate(n))
                g_5aa12c.f40c940(N8P);
            break;
        case 0x5b:
            if (n8_gate(n))
                g_5aa12c.f40f0b0(N8P);
            break;
        case 0x5c:
            if (n8_gate(n))
                g_5aa12c.f411220(N8P);
            break;
        case 0x5d:
            if (n8_gate(n))
                g_5aa12c.f483f30(N8P);
            break;
        case 0x5e:
            if (n8_gate(n))
                g_5aa12c.f483e70(N8P);
            break;
        case 0x5f:
            g_5cd358.net_handle_checksum_packet(N8P);
            break;
        case 0x60:
            g_5aa12c.f484090(N8P);
            break;
        case 0x61:
            if (n8_gate(n))
                g_5aa12c.f484030(N8P);
            break;
        }
        if (app_quit_flag == 0) {
            switch (op) {
            case 0xd:
            case 0x18:
            case 0x27:
            case 0x28:
            case 0x2a:
            case 0x31:
            case 0x32:
            case 0x41:
            case 0x44:
            case 0x45:
            case 0x54:
            case 0x55:
            case 0x56:
            case 0x57:
            case 0x58:
            case 0x5c:
                g_5cd358.net_post_checksum_packet(id, op);
                if (g_584c18 != 0) {
                    if (op != 0x32) {
                        if (op != 0x31)
                            return 1;
                        char a = *((G7Lv *)((char *)&g_5aa12c + (2116)))->net_option_at(8);
                        char *q = ((G7Lv *)((char *)&g_5aa12c + (2116)))->net_option_at(8);
                        if ((int)a * (int)q[4] != 0)
                            return 1;
                    }
                    g_res.save_trim_temp_log(1, 20000);
                }
            }
        }
    }
    return 1;
}
