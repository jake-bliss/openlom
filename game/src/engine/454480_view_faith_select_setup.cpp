#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/hud_time.h"
extern int g_58364c;
struct D3Any454480 {
    void tick_alarm_list_clear() __asm__("__ZN8G1BListA21tick_alarm_list_clearEv");
    void turn_alarm_list_clear() __asm__("__ZN8G1BListB21turn_alarm_list_clearEv");
    void event_alarm_list_clear() __asm__("__ZN8G1BListC22event_alarm_list_clearEv");
    void f40e220() __asm__("__ZN8G1CListA7f40e220Ev");
    void champion_brain_list_clear() __asm__("__ZN8G1CListC25champion_brain_list_clearEv");
    void f4a4f20(int a, int b, int c) __asm__("__ZN8Mp4a4f209map_allocEiii");
    void f51ab30(int a, int b, int c, int d) __asm__("__ZN7E4GBase3v10Eiiii");
    void f469d80(float a) __asm__("__ZN5G3FLt21camera_set_rotation_xEf");
    void f469e80(float a) __asm__("__ZN6G3FLtB21camera_set_rotation_zEf");
    void f4a9ca0(int a) __asm__("__ZN3Map10notify_locEi");
    void region_map_alloc(int a, int b) __asm__("__ZN4G9Tm16region_map_allocEii");
    D3Any454480 *display_lock_render_buffer() __asm__("__ZN6G4CGfx26display_lock_render_bufferEv");
    void f495db0(void *p, int a, int b) __asm__("__ZN5E2Pl37pl_blitEP4E2Spii");
    void display_unlock_render_buffer(D3Any454480 *p) __asm__("__ZN6G4CGfx28display_unlock_render_bufferEPi");
    void f495370(const char *name) __asm__("__ZN4D4Pl20surface_load_pictureEPKc");
    void f505970(int a, int b) __asm__("__ZN5G11Sa23game_set_mode_tick_timeEii");
    void f5059a0(int a, float b) __asm__("__ZN5G11Sb19game_set_mode_scaleEif");
    void f5000f0(int a) __asm__("__ZN4D5Sc19scene_switch_5000f0Ei");
    void f504ce0(int a, int b) __asm__("__ZN4E4Sc12view_refreshEii");
    lom_iptr f482ac0(int a, int b) __asm__("__ZN9GameState4findEii");
};
struct D3Hud454480 : GameState {
    int f481610(int a) __asm__("__ZN10E2Gs48161013time_set_viewEi");
    void f480130(int a, void *b, int c, int d, int e, int f, int g, int *h, int *i, int j, int k) __asm__("__ZN10J1Ob48013016army_add_unit_atEiiiiiiiPiS0_ii");
    int view_faith_select_setup();
};
struct D3Cnt454480 {
    int *p;
    int a, b, c, d;
    D3Cnt454480(char *self)
    {
        d = lom_cld(8, &(*(int *)(self + (2432))));
        c = lom_cld(8, &(*(int *)(self + (2424))));
        g_58364c = g_58364c + 0x14;
        a = 0;
        b = 0;
        p = (int *)(self + (2416));
    }
    ~D3Cnt454480() { g_58364c = g_58364c - 0x14; }
};
extern int local_player_record_index;
#define R584 ((char *)&g_584ae8)
#define RST ((char *)&g_state)
int D3Hud454480::view_faith_select_setup()
{
    char *self = (char *)this;
    *(int *)(self + ( 320 )) = *(int *)(R584 + ( 12076 ));
    *(int *)(self + ( 324 )) = *(int *)(R584 + ( 12084 ));
    ((D3Any454480 *)(self + (31312)))->tick_alarm_list_clear();
    ((D3Any454480 *)(self + (31344)))->turn_alarm_list_clear();
    ((D3Any454480 *)(self + (31376)))->event_alarm_list_clear();
    ((D3Any454480 *)(self + (31400)))->f40e220();
    ((D3Any454480 *)(self + (31424)))->f40e220();
    ((D3Any454480 *)(self + (31448)))->champion_brain_list_clear();
    ((D3Any454480 *)(self + (29616)))->f4a4f20(0x18, 0x18, 1);
    ((D3Any454480 *)(R584 + ( 12000 )))->f51ab30(0xc, 0xc, 0x15c, 0xe4);
    ((D3Any454480 *)(R584 + ( 12000 )))->f469d80(223.5f);
    ((D3Any454480 *)(R584 + ( 12000 )))->f469e80(22.5f);
    ((D3Any454480 *)(self + (29616)))->f4a9ca0(1);
    ((D3Any454480 *)(self + (31536)))->region_map_alloc(*(int *)(self + (29812)), *(int *)(self + (29816)));
    ((D3Any454480 *)(self + (2416)))->f495370("lbm\\strt3_bk.lbm");
    ((D3Any454480 *)(self + (2352)))->f495370("lbm\\strt3_fr.lbm");
    D3Cnt454480 o(self);
    D3Any454480 *t = ((D3Any454480 *)R584)->display_lock_render_buffer();
    *(int *)(R584 + ( 12436 )) = 0;
    *(int *)(R584 + ( 12440 )) = 0;
    *(int *)(self + (2480)) = 0;
    *(int *)(self + (2484)) = 0;
    t->f495db0(&o, 0, 0);
    ((D3Any454480 *)R584)->display_unlock_render_buffer(t);
    ((D3Any454480 *)R584)->f505970(8, 0x42);
    ((D3Any454480 *)R584)->f5059a0(8, 0.12999999523162842f);
    f481610(8);
    ((D3Any454480 *)R584)->f5000f0(8);
    ((D3Any454480 *)R584)->f504ce0(1, 0);
    int i = 0;
    if (0 < fb4) {
        int off = 0;
        do {
            StartRec *e = (StartRec *)(((lom_ix(off) - 0) / 56 * 96 + 0) + (char *)fb8);
            int l28, l24;
            f480130(e->f10, e->f18, local_player_record_index, e->f08, 100, e->f54, 1000, &l28, &l24, 0, -1);
            lom_uptr u = ((D3Any454480 *)self)->f482ac0(l28, 0);
            i++;
            lom_cst(8, &((StartRec *)(((lom_ix(off) - 0) / 56 * 96 + 0) + (char *)fb8))->f00,  (u ? *(int *)((char *)u + (80)) + 1 : 0));
            off += 0x38;
        } while (i < fb4);
    }
    return 1;
}
