#include "../../include/lom/unit.h"
#include "../../include/lom/game/army/turn_lists.h"
#include "../../include/lom/lp64.h"
void G1CListC::champion_brain_list_enum_matching(Entity *ent, unsigned tag, lom_svpay payload, int unused, int key)
{
    GameScript *vm = (GameScript *)ent;
    struct { int idx; G1CNodeC *next; } T;
    T.next = head;
    G1CNodeC *cur;
    while (true) {
        do {
            cur = T.next;
            if (cur == 0)
                return;
            T.next = LOM_I2P(G1CNodeC *, cur->f4c);
        } while (cur->c18 != key);
        int b;
        if (cur->champion_brain_locate_owner(&ent, &T.idx) != 0) {
            int a = ent->id;
            VM_PUSH_LOCALVAL(vm, 1, a);
            b = T.idx;
        } else {
            int a = -1;
            VM_PUSH_LOCALVAL(vm, 1, a);
            b = -1;
        }
        VM_PUSH_LOCALVAL(vm, 1, b);
        int k = cur->f04;
        VM_PUSH_LOCALVAL(vm, 1, k);
        vm->exec_value(tag, payload);
        int t = vm->exit_flag;
        vm->exit_flag = vm->quit_flag;
        if (t != 0)
            return;
    }
}
