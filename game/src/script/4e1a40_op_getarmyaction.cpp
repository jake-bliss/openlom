#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4c5.h"
#include "../../include/lom/nfield.h"
#define W4C5_BODY \
    { \
        int *p = ((W4c5E446be0 *)e)->f446be0(&L.t); \
        int d = *p - W4C5F(e, 0x44); \
        act = (d > 0) + 3; \
        goto L_push; \
    }
void __cdecl op_getarmyaction(GameScript *vm)
{LOM_UNSHIFTED("src/vm/4e1a40_op_getarmyaction.cpp: view parted flow: V:__Z16op_getarmyactionP10GameScript:e:73998@src/vm/4e1a40_op_getarmyaction.cpp + 0x0 as T:B13@src/eng/43e910_building_enum_possible.cpp");
    EngUnit *u;
    struct { int extra; int t; } L;
    int flag = 0, act;
    L.extra = -1;
    if (!fetch_unit(vm, &u)) {
        act = 0;
    } else if (W4C5F(u, 2184) >= 0) {
        act = 2;
        if (((W4c5U420970 *)u)->f420970() != 0)
            flag = 1;
        L.extra = ((W4c5U420970 *)u)->army_turns_to_destination();
    } else if ((W4C5F(u, 96) & 0x1c00000) != 0) {
        char *e = ((B482ac0 *)g_5aa12c)->f482ac0(W4C5F(u, 80), 2);
        ((W4c5S521e00 *)((char *)u + (384)))->f521e00();
        if (e != 0) {
            int s = W4C5F(e, 176);
            if (s == 0xe) {
                int *r = ((W4c5S521e00 *)((char *)u + (384)))->f521e00();
                if ((*(int *)((char *)(void *)((lom_iptr)(e) | 0) + (264))) >= 0 && r[(16)] == 0) {
                    act = 5;
                    goto L_push;
                }
            } else {
                if (s != 9 && s != 10 && s != 0xc) {
                    act = 3;
                    goto L_push;
                }
                int *r = ((W4c5S521e00 *)((char *)u + (384)))->f521e00();
                s = ( lom_cld ( 8 , & W4C5F(e, 176 ) ));
                if (s == 9 && r[(16)] == 0) {
                    { int *p = ((W4c5E446be0 *)e)->f446be0(&L.t); int d = *p - PF(e, int, 136); act = (d > 0) + 3; goto L_push; }
                }
                if (s == 10 && r[(16)] == 1) {
                    { int *p = ((W4c5E446be0 *)e)->f446be0(&L.t); int d = *p - PF(e, int, 136); act = (d > 0) + 3; goto L_push; }
                }
                if (s == 0xc && r[(16)] == 2) {
                    { int *p = ((W4c5E446be0 *)e)->f446be0(&L.t); int d = *p - PF(e, int, 136); act = (d > 0) + 3; goto L_push; }
                }
            }
        }
        act = 3;
    } else {
        act = 1;
        if (((W4c5U420970 *)u)->f420970() != 0)
            flag = act;
    }
L_push:
    VM_PUSH_LOCALVAL(vm, 1, act);
    VM_PUSH_LOCALVAL(vm, 1, flag);
    VM_PUSH_LOCALVAL(vm, 1, L.extra);
}
