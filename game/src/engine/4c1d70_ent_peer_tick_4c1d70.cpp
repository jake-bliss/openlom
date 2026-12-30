#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
#include "../../include/lom/lp64.h"
extern char knockout_prisoner_callback[];
extern char g_5a7cf0[];
void G8Ent::f4c1d70()
{
    if (G2C(int, 2376) != -1) {
        G8Gst *gs = (G8Gst *)&g_5aa12c;
        char *o = (char *)gs->f482ac0(G2C(int, 2376), 0);
        if (o != 0 && *(int *)(o + (2384)) == 0) {
            *(int *)(o + (2384)) = 2;
            *(int *)(o + (2392)) = *(int *)(o + (2392)) + 1;
            G8Vm *vm = *(G8Vm **)&game_script_vm;
            G8Pr e1;
            e1.a = 1;
            e1.b = ( lom_cld ( 8 , & G2C(int, 80 ) ));
            if (vm->cnt != 0) {
                int n = vm->cnt - 1;
                vm->cnt = n;
                ((G8Pr *)vm->st)[n] = e1;
            } else {
                *(int *)((char *)vm + (248)) = 3;
                vm->f4d4550();
                *(int *)((char *)vm + (248)) = 0;
                *(int *)((char *)vm + (288)) = 0;
            }
            vm = *(G8Vm **)&game_script_vm;
            G8Pr e2;
            e2.a = 1;
            e2.b = G2C(int, 2376);
            if (vm->cnt != 0) {
                int n = vm->cnt - 1;
                vm->cnt = n;
                ((G8Pr *)vm->st)[n] = e2;
            } else {
                *(int *)((char *)vm + (248)) = 3;
                vm->f4d4550();
                *(int *)((char *)vm + (248)) = 0;
                *(int *)((char *)vm + (288)) = 0;
            }
            (*(G8Vm **)&game_script_vm)->f4d05e0(*(int *)&knockout_prisoner_callback, LOM_GPAY(*(int *)&g_5a7cf0));
        }
        if (*(int *)(o + (2392)) >= 4)
            gs->f4c1e80(G2C(int, 2376), 0x25);
    }
}
