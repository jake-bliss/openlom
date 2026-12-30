#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#define PUSH_R(vm, T, P) \
    do { \
        ScriptValue v_; \
        v_.tag = (T); \
        v_.i = (P); \
        int n_ = (vm)->sp; \
        if (n_ != 0) { \
            n_--; \
            (vm)->sp = n_; \
            (vm)->stack[n_] = v_; \
        } else { \
            (vm)->raise_error(3); \
        } \
    } while (0)
int G7Slots::net_assign_leader(int pl, int u)
{
    int neg;
    int idx;
    if (u < 0) {
        neg = 1;
        idx = -1;
    } else {
        neg = 0;
        idx = f4b6b30(u);
        if (b[idx] != 0)
            return 0;
    }
    ((G7Gs3 *)&g_state)->f483c90(pl, u);
    char *p;
    if (pl < 0 || pl >= 16)
        p = 0;
    else
        p = (char *)&g_state.players[pl];
    strcpy(p + (128), g_579274);
    if (a[pl] != -1) {
        int old = f4b6b30(a[pl]);
        f4b6bb0(old, pl);
        if ((char)assign_leader_callback == 6 && (assign_leader_callback & 0x100) == 0) {
            {
                G7Un *w = game_script_vm;
                ScriptValue z;
                z.tag = 1;
                z.i = 0;
                w->push_value(z);
            }
            {
                G7Un *w = game_script_vm;
                ScriptValue z;
                z.tag = 1;
                z.i = 0;
                w->push_value(z);
            }
            G7Un *vm = game_script_vm;
            PUSH_R(vm, 1, old);
            game_script_vm->f4d05e0(assign_leader_callback, LOM_GPAY(net_assign_leader_callback_payload));
        }
    }
    a[pl] = u;
    if (!neg) {
        b[idx] = 1;
        if ((char)assign_leader_callback == 6 && (assign_leader_callback & 0x100) == 0) {
            int cnt = n != 0 ? n->net_local_computer_id() : 1;
            G7Un *vm = game_script_vm;
            VM_PUSH_LOCALVAL(vm, 1, pl + 1 != cnt ? 0 : -1);
            vm = game_script_vm;
            VM_PUSH_LOCALVAL(vm, 1, -1);
            vm = game_script_vm;
            VM_PUSH_LOCALVAL(vm, 1, idx);
            game_script_vm->f4d05e0(assign_leader_callback, LOM_GPAY(net_assign_leader_callback_payload));
        }
    }
    return 1;
}
