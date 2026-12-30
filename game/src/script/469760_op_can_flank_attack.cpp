#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4b2.h"
void __cdecl can_flank_attack_q(GameScript *vm)
{
    int cnt, tot;
    int r = ((B406e10 *)g_5ae958)->f406e10(g_5577c8);
    int last = *(int *)(map_entity_table + (48));
    tot = cnt = 0;
    for (int i = *(int *)(map_entity_table + (72)); i <= last; i++) {
        W4b2Army *e = (W4b2Army *)((W4b2_4f6000 *)map_entity_table)->f4f6000(i);
        if (e != 0 && *(int *)((char *)e + (8)) == 0 && !e->f407d50() && !e->f420620() &&
            *(int *)((char *)e + (144)) == g_5577c8) {
            if (e->f421840() > r)
                cnt++;
            tot++;
        }
    }
    if (tot <= 5) {
        VM_PUSH_LOCALVAL(vm, 1, 0);
    } else if (cnt * 100 / tot > 25) {
        VM_PUSH_LOCALVAL(vm, 1, -1);
    } else {
        VM_PUSH_LOCALVAL(vm, 1, 0);
    }
}
