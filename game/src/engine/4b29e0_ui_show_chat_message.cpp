#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
extern char g_5cd34c[];
extern int __cdecl f4026a0(ScriptValue *, int *, int *, int *) __asm__("__Z19script_value_decodePK11ScriptValuePiS2_Pf");
#ifdef __LP64__
#define SL4b29e0 sl
#else
#define SL4b29e0 ((char *)b)
#endif
void G7Cp::ui_show_chat_message(int a, int b, char *c)
{
    G7Rc r;
    if (a != local_player_record_index && b != -1 && b != local_player_record_index)
        return;
#ifdef __LP64__
    char *sl = (char *)this + ((lom_ix(a * 200) - 0) / 200 * 328 + 0) + (640);
#else
    b = (int)((char *)this + a * 200 + 0x1a0);
#endif
    if (*(int *)SL4b29e0 != 0)
        g7_4b2820(SL4b29e0);
    Player *p = (a >= 0 && a < 16) ? &g_state.players[a] : 0;
    if (p == 0)
        return;
    int v = f483c50(a);
    G7Un *vm = game_script_vm;
    LOM_PUSH_FIELDS(vm, (1), v);
    game_script_vm->f4d05e0(t5d4, LOM_GPAY(v5d8));
    vm = game_script_vm;
    ScriptValue sv;
    LOM_POP_VALUE_RAISE(vm, sv);
    int err = vm->error_code;
    vm->error_code = 0;
    vm->error_aux = 0;
    char *s = 0;
    if (err == 0) {
        if ((sv.tag & 0xff) == 8)
            s = LOM_SVS(char *, sv);
        else
            vm->throw_error(0xe);
    }
    ((G7Chk *)(SL4b29e0 + ( 168 )))->f495370(s);
    G7Cv *cv = (G7Cv *)(SL4b29e0 + 8);
    cv->surface_allocate(0x280, 0xe, 1);
#ifdef __LP64__
    cv->f497270(0, 0, cv->w4, cv->w8, 0);
#else
    cv->f497270(0, 0, *(int *)(((char *)b) + 0xc), *(int *)(((char *)b) + 0x10), 0);
#endif
    r.a = 0;
    r.b = 0;
    r.c = 0x27f;
    r.d = 0xe;
    vm = game_script_vm;
    LOM_PUSH_FIELDS(vm, (1), a);
    game_script_vm->f4d05e0(t5dc, LOM_GPAY(v5e0));
    vm = game_script_vm;
    ScriptValue sv2;
    int l10, l14, l18;
    LOM_POP_VALUE_RAISE(vm, sv2);
    if (!f4026a0(&sv2, &l10, &l18, &l14))
        vm->throw_error(0xe);
    lom_iptr pal;
    if (l10 < 0)
        pal = (*(G7Dst **)((char *)this + (2104)))->db->f10;
    else
        pal = ((G7Pal *)&g_5cd34c)->sprite_ref_palette_get(l10);
    G7Dst *d = *(G7Dst **)((char *)this + (2104));
    lom_iptr old = d->db->f10;
    d->db->f10 = pal;
    switch (a) {
    case 0:
    case 2:
        (*(G7Dst **)((char *)this + (2104)))->f47f230(cv, c, &r, 1, -1, 0);
        break;
    case 1:
    case 3:
        (*(G7Dst **)((char *)this + (2104)))->f47f230(cv, c, &r, 1, -1, 0);
        break;
    default:
        (*(G7Dst **)((char *)this + (2104)))->f47f230(cv, c, &r, 2, -1, 0);
        break;
    }
    (*(G7Dst **)((char *)this + (2104)))->db->f10 = old;
    *(int *)SL4b29e0 = 1;
    *(int *)(SL4b29e0 + 4) = GetTickCount();
}
