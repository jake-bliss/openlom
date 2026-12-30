#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_h_c.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
#include "lom_enhanced.h"
extern int combat_mouse_track_proc, g_5a7d80, g_573420;
extern int lom_screens[] __asm__("_g_5a8078");
extern int lom_screen_at __asm__("_local_player_record_index");
struct LomPanelVm {
    void run(unsigned, lom_svpay, int) __asm__("__ZN10GameScript12exec_checkedEj9lom_svpayi");
};
void lom_battle_panel_redraw(GameScript *vm)
{
    if (lom_fix(FIX_PANEL_REFRESH) && lom_screens[lom_screen_at << 8] == 3 &&
        g_573420 == -1 && (combat_mouse_track_proc & 0xff))
        ((LomPanelVm *)vm)->run(combat_mouse_track_proc, LOM_GPAY(g_5a7d80), 0);
}
#endif
void __cdecl op_spellhit(GameScript *vm)
{
    int a, b, c, d;
    {
        ScriptValue v = ((OhcVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &c, (int *)&g, (float *)&f)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = ((OhcVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &d, &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = ((OhcVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &b, &f, &g)) { vm->throw_error(0xe); return; }
    }
    {
        ScriptValue v = ((OhcVM *)vm)->pop_raise_inline();
        int f; float g;
        if (!script_value_decode(&v, &a, &f, &g)) { vm->raise_error(0xe); return; }
    }
    EngUnit *u;
    int idx;
    if (fetch_unit2(vm, &u, &idx)) {
        if (!(u->flags & 0x1c00000)) {
            if (a >= 0)
                ((OhcUnit2 *)u)->f41efa0(a);
            if (b >= 0) {
                ((OhcUnit2 *)u)->f41dbd0(b, d, c);
                ((OhcUnit2 *)u)->f41dc10(1);
            }
#ifdef __LP64__
            lom_battle_panel_redraw(vm);
#endif
        }
    }
}
