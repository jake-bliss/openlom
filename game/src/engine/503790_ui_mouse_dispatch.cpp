#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
struct D5Ms {
    int tooltip_hide() __asm__("__ZN5G4CUi12tooltip_hideEv");
    int f503040(int a) __asm__("__ZN4D1Us8ui_stateEi");
    int cursor_set_position(int x, int y) __asm__("__ZN5G4CUi19cursor_set_positionEii");
    int f46c700(int a, int x, int y) __asm__("__ZN6G3NObj21container_mouse_eventEiii");
    int f500bf0(int x, int y) __asm__("__ZN5E3Cur21ui_update_edge_scrollEii");
    int f48dd30(int a, int x, int y) __asm__("__ZN5D4Win15dialog_on_mouseEiji");
    int cursor_set_type(int a) __asm__("__ZN5G4CUi15cursor_set_typeEj");
    int f4a6e60(int x, int y) __asm__("__ZN3Map7find_idEii");
    int tooltip_reset() __asm__("__ZN5G4CUi13tooltip_resetEv");
    int f4d09a0(int a, lom_svpay b, int c) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
    int f5041a0(int x, int y) __asm__("__ZN4E4Cu7f5041a0Eii");
    int f47b490(int a, int x, int y) __asm__("__ZN4G4CB7f47b490Eiii");
    int f484e10() __asm__("__ZN5G5GsZ14game_pause_getEv");
    int f5017d0(int a, int x, int y) __asm__("__ZN4L5Hc15ui_event_5017d0Eiii");
    int sel_get_current_army_id() __asm__("__ZN4G12Z23sel_get_current_army_idEv");
    int sel_get_current_city_id() __asm__("__ZN5G12Z423sel_get_current_city_idEv");
    int drag_box_stop() __asm__("__ZN5G4CUi13drag_box_stopEv");
    D5Ms *sel_find_current_army() __asm__("__ZN4G12Z21sel_find_current_armyEv");
    int f4a6180(int x, int y) __asm__("__ZN10MapX4a618017map_loc_at_screenEii");
    int f52c0c0(int x, int y, int a, int b, int c) __asm__("__ZN4E4Gg14sel_group_moveEiiiii");
    int f4fe180() __asm__("__ZN5G10Rn14run_clr_4fe180Ev");
    int f4fe020() __asm__("__ZN5G10Cl10clr_4fe020Ev");
    int selection_clear() __asm__("__ZN5G12Bt15selection_clearEv");
    int f4fbe20() __asm__("__ZN5G10Lr21path_marker_clear_allEv");
    int f4d05e0(int a, lom_svpay b) __asm__("__ZN10GameScript13exec_value_svE11ScriptValue");
    int drag_box_start() __asm__("__ZN5G4CUi14drag_box_startEv");
    int cursor_drag_box_active() __asm__("__ZN5G4CUi22cursor_drag_box_activeEv");
    lom_iptr drag_box_rect_pointer() __asm__("__ZN5G4CUi21drag_box_rect_pointerEv");
    int f4fc070(D5Ms *s, lom_iptr a) __asm__("__ZN4D4Ls15list_run_4fc070EP4D4Pll");
    int f4a8470(int x, int y, int z) __asm__("__ZN3Map5id_atEiii");
    lom_iptr f482ac0(int id, int k) __asm__("__ZN9GameState4findEii");
    int f4552b0(int id) __asm__("__ZN5G2rSl25spell_slot_has_ent_4552b0Ei");
    int f455540(int *p, int id) __asm__("__ZN7G3IThis26unit_find_free_cell_455540EPii");
    int f420620() __asm__("__ZN6ArmySl17army_slot0_420620Ev");
    int f458170() __asm__("__Z16gate_state_not_7v");
    int f52e220(lom_uptr o) __asm__("__ZN4D2Z610sq_recruitEP7G12Un48");
    int f407d50() __asm__("__ZN4G1BT32combat_unit_blocked_flags_407d50Ev");
    int f420580() __asm__("__ZN6ArmyQL18army_player_420580Ev");
    int f52be00() __asm__("__ZN5G12Z37f52be00Ev");
    int f454ec0(int x, int y) __asm__("__ZN4G2rW23spell_ent_lookup_454ec0Eii");
    int f500bb0() __asm__("__ZN5G10Wc14app_post_closeEv");
    int f503250(int x, int y, int m) __asm__("__ZN4E3Sc12click_503250Eiii");
};
extern int g_573420;
extern char ui_edge_scroll_dir;
extern int combat_mouse_track_proc, g_5a7d80;
extern int army_changed_proc, g_5a7bf8;
extern int g_5a9e34;
extern D5Ms g_5a9e04;
extern D5Ms g_5ae8e8;
extern D5Ms map_entity_table;
extern D5Ms *game_script_vm;
#define OF(o) (*(int *)((char *)this + (o)))
#define SLOT ((D5Ms *)((char *)this + OF(0x232a4) * 0x400 + 0x232a8))
struct D5Th {
    int ui_mouse_dispatch(int msg, int x, int y);
};
int D5Th::ui_mouse_dispatch(int msg, int x, int y)
{
    int ok = 1;
    switch (msg) {
    case 0x201:
        OF(636) = 0;
        OF(153660) = 1;
        OF(153664) = GetTickCount();
        OF(153668) = x;
        OF(153672) = y;
        ((D5Ms *)((char *)lom_gv_5a9e04))->tooltip_hide();
        break;
    case 0x202:
        OF(153660) = 0;
        OF(153676) = GetTickCount();
        OF(153680) = x;
        OF(153684) = y;
        if (OF(636) == 0)
            ok = false;
        break;
    case 0x204:
        OF(636) = 0;
        OF(153688) = 1;
        OF(153692) = GetTickCount();
        OF(153696) = x;
        OF(153700) = y;
        ((D5Ms *)&g_584ae8)->f503040(0);
        ((D5Ms *)((char *)lom_gv_5a9e04))->tooltip_hide();
        break;
    case 0x205:
        OF(153688) = 0;
        OF(153704) = GetTickCount();
        OF(153708) = x;
        OF(153712) = y;
        if (OF(636) == 0)
            ok = false;
        break;
    }
    if (msg == 0x200)
        ((D5Ms *)((char *)lom_gv_5a9e04))->cursor_set_position(x, y);
    if (lom_cld(8, &(OF(153792))) != 0)
        return ((D5Ms *) ( lom_cld ( 8 , &OF(153792 ) )))->f46c700(msg, x, y);
    D5Ms *w = (D5Ms *)((char *)lom_gv_5a9e04);
    ((D5Ms *)this)->f500bf0(x, y);
    if (lom_cld(8, &(OF(153784))) != 0 && OF(632) != 6 && ok) {
        int before = OF(154124);
        if (((D5Ms *) ( lom_cld ( 8 , &OF(153784 ) )))->f48dd30(msg, x, y) != 0) {
            int m = *(int *)((char *)this + OF(145464) * 0x400 + ( 146212 ));
            if (before == OF(154124) && (m == 2 || m == 3) && OF(12008) == -1)
                w->cursor_set_type(0x2b);
            if (msg != 0x201 && msg != 0x204)
                return 1;
            OF(636) = 1;
            return 1;
        }
    }
    D5Ms *mp = (D5Ms *)((char *)this + (184536));
    int cell = mp->f4a6e60(x, y);
    int keep = g_573420;
    if (cell != g_5a9e34) {
        g_5a9e04.tooltip_reset();
        keep = g_573420;
        if (*(int *)((char *)this + OF(145464) * 0x400 + ( 146212 )) == 3) {
            keep = cell;
            if (cell == -1 && g_573420 != -1)
                game_script_vm->f4d09a0(combat_mouse_track_proc, LOM_GPAY(g_5a7d80), 0);
        }
    }
    g_573420 = keep;
    if (OF(154744) != 0) {
        ((D5Ms *)this)->f5041a0(x, y);
        return ((D5Ms *)this)->f47b490(msg, x, y);
    }
    D5Ms *tb = (D5Ms *)((char *)this + (154920));
    if (tb->f484e10() != 0)
        return 1;
    if (((D5Ms *)this)->f5017d0(msg, x, y) != 0)
        return 1;
    int r52 = ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->sel_get_current_army_id();
    ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->sel_get_current_city_id();
    int mode = *(int *)((char *)this + OF(145464) * 0x400 + ( 146212 ));
    switch (mode) {
    case 2:
    case 5:
    case 6:
        w->drag_box_stop();
        switch (msg) {
        case 0x200:
            ((D5Ms *)this)->f5041a0(x, y);
            ((D5Ms *)this)->f500bf0(x, y);
            if (ui_edge_scroll_dir != -1) {
                ((D5Ms *)&g_5a9e04)->tooltip_hide();
                return 1;
            }
            break;
        case 0x201:
            ((D5Ms *)this)->f503250(x, y, r52);
            return 1;
        case 0x203:
            if (((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->sel_find_current_army() != 0) {
                mp->f4a6180(x, y);
                ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52c0c0(x, y, 1, 1, 0);
                return 1;
            }
            break;
        case 0x204:
            OF(143880) = 1;
            OF(143876) = GetTickCount();
            return 1;
        case 0x205:
            if (0 < OF(154888)) {
                ((D5Ms *)this)->f4fe180();
                ((D5Ms *)this)->f4fe020();
                return 1;
            }
            ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->selection_clear();
            map_entity_table.f4fbe20();
            ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->selection_clear();
            game_script_vm->f4d05e0(army_changed_proc, LOM_GPAY(g_5a7bf8));
            ((D5Ms *)this)->f4fe020();
            return 1;
        }
        break;
    case 3:
    case 4:
        switch (msg) {
        case 0x200:
            ((D5Ms *)this)->f5041a0(x, y);
            ((D5Ms *)this)->f500bf0(x, y);
            if (ui_edge_scroll_dir != -1) {
                ((D5Ms *)&g_5a9e04)->tooltip_hide();
                return 1;
            }
            break;
        case 0x201: {
            G5Rect rc;
            rc.l = 0;
            rc.t = 0;
            rc.r = 0x27f;
            rc.b = 0x17f;
            if (PtInRect(&rc, x, y) != 0) {
                w->drag_box_start();
                return 1;
            }
            w->drag_box_stop();
            return 1;
        }
        case 0x202: {
            if (w->cursor_drag_box_active() != 0) {
                lom_iptr r = w->drag_box_rect_pointer();
                ((D5Ms *)((char *)lom_gv_5ae974))->f4fc070(((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468))), r);
                w->drag_box_stop();
                return 1;
            }
            int c2 = mp->f4a8470(x, y, 0);
            lom_uptr o = tb->f482ac0(c2, 0);
            if (o == 0) {
                int c3 = mp->f4a6e60(x, y);
                if (c3 == -1 || *(unsigned char *)&g_583100 != 2)
                    goto L_e34;
                if (((D5Ms *)&g_5ae8e8)->f4552b0(c3) != 0) {
                    ((D5Ms *)&g_5ae8e8)->f455540(&x, c3);
                    ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52c0c0(x, y, 0, 0, 1);
                    w->drag_box_stop();
                    return 1;
                }
                o = tb->f482ac0(c3, 7);
                if (o == 0)
                    goto L_e34;
                o = tb->f482ac0(*(int *)(o + (136)), 0);
                if (o == 0) {
                    w->drag_box_stop();
                    return 1;
                }
            }
            if (((D5Ms *)o)->f420620() != 0) {
                if (((D5Ms *)o)->f458170() == 0) {
                    ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52e220(o);
                    w->drag_box_stop();
                    return 1;
                }
            L_e34:
                ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52c0c0(x, y, 0, 0, 0);
                w->drag_box_stop();
                return 1;
            }
            if (((D5Ms *)o)->f407d50() != 0) {
                ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52c0c0(x, y, 0, 0, 0);
                w->drag_box_stop();
                return 1;
            }
            ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52e220(o);
            w->drag_box_stop();
            return 1;
        }
        case 0x205: {
            int c2 = mp->f4a8470(x, y, 0);
            lom_uptr o = tb->f482ac0(c2, 0);
            if (o == 0) {
                int c3 = mp->f4a6e60(x, y);
                o = tb->f482ac0(c3, 7);
                if (o != 0) {
                    o = tb->f482ac0(*(int *)(o + (136)), 0);
                    if (((D5Ms *)o)->f420580() != 0 && ((D5Ms *)o)->f420620() != 0)
                        ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52be00();
                }
            } else {
                if (((D5Ms *)o)->f420580() == 0 || ((D5Ms *)o)->f420620() == 0)
                    ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->selection_clear();
                else
                    ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->f52be00();
            }
            ((D5Ms *)((char *)this + (*(int *)((char *)this + (145464))) * 0x400 + (145468)))->selection_clear();
            game_script_vm->f4d05e0(army_changed_proc, LOM_GPAY(g_5a7bf8));
            return 1;
        }
        }
        break;
    default:
        if (msg == 0x201)
            ((D5Ms *)this)->f500bb0();
        break;
    case 8:
        if (msg == 0x202 && mode == 8) {
            tb->f454ec0(x, y);
            return 1;
        }
    }
    return 1;
}
