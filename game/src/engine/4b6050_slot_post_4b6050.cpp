#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
#define PA(vm, V) \
    do { \
        if ((vm)->sp != 0) { \
            int n_ = (vm)->sp - 1; \
            (vm)->sp = n_; \
            ScriptValue *s_ = (vm)->stack; \
            s_[n_].tag = 1; \
            s_[n_].i = (V); \
        } else { \
            (vm)->throw_error(3); \
        } \
    } while (0)
void G7Kt::f4b6050()
{
    G7Un *vm;
    int i = 0;
    int *q = slot;
    unsigned st = assign_leader_callback;
    do {
        if (*q != 0 && (char)st == 6 && (st & 0x100) == 0) {
            int r = f4b6030((n4b2c == 0 ? 1 : n4b2c->net_local_computer_id()) - 1);
            if (r >= 0) {
                r = f4b6b30(f4b6030((n4b2c == 0 ? 1 : n4b2c->net_local_computer_id()) - 1));
                vm = game_script_vm;
                LOM_PUSH_INT_THROW(vm, 1, (-(unsigned)(i == r)));
            } else {
                vm = game_script_vm;
                LOM_PUSH_INT_THROW(vm, 1, (0));
            }
            vm = game_script_vm;
            LOM_PUSH_INT_THROW(vm, 1, (-1));
            vm = game_script_vm;
            if (vm->sp != 0) {
                ScriptValue *s_ = vm->stack;
                int n_ = vm->sp - 1;
                vm->sp = n_;
                lom_cst(8, &(s_[n_].tag),  (1));
                lom_cst(8, &(s_[n_].i),  (i));
            } else {
                vm->throw_error(3);
            }
            game_script_vm->f4d05e0(assign_leader_callback, LOM_GPAY(net_assign_leader_callback_payload));
            st = assign_leader_callback;
        }
        i++;
        q++;
    } while (i < 8);
}
