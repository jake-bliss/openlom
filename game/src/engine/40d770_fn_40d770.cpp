#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/types/script_push.h"
struct VmX : GameScript {};
struct Node {
    int a;
    char lom_gap_0[4]; int b;
    char lom_gap_1[4]; int cnt;
    char lom_gap_2[4]; char p0c[0x40 - 0xc];
    char lom_gap_3[52]; Node *next;
    void f40d310(VmX *vm) __asm__("__ZN5ArmyH20move_alarm_node_fireEP1Q");
};
struct Self {
    Node *head;
    char p04[8];
    char lom_gap_0[4]; int busy;
    void f40d760(Node *n) __asm__("__ZN13G1CFree40d7609tu_40d760EP13G1CNode40d760");
    void go(VmX *vm, int v);
};
extern int g_578138;
void Self::go(VmX *vm, int v)
{
    Node *prev = 0;
    Node *cur;
    LOM_SLOT_DECL(vm)
    int res = LOM_SLOT(vm);
    ScriptValue sv;
    int val;
    int r;
    busy = 1;
    cur = head;
    while (cur != 0) {
        LOM_PUSH_FIELDS(vm, (1), v);
        vm->exec_checked(cur->a, LOM_SVI32(cur->b), 0);
        LOM_POP_RAW(vm, sv.tag, val);
        r = res;
        switch (sv.tag & 0xff) {
        case 1:
            r = val;
            break;
        case 2:
            r = val >> 8;
            break;
        case 4:
            r = (int)*(float *)&val;
            break;
        default:
            vm->throw_error(14);
        }
        res = r;
        if (res != 0) {
            cur->f40d310(vm);
            if (cur->cnt != 0) {
                int c = cur->cnt - 1;
                lom_cst(8, &(cur->cnt),  (c));
                if (c < 1 || g_578138 != 0) {
                    Node *nx = cur->next;
                    if (prev == 0) {
                        head = nx;
                        f40d760(cur);
                    } else {
                        prev->next = nx;
                        f40d760(cur);
                    }
                    cur = nx;
                    continue;
                }
            }
        }
        prev = cur;
        cur = cur->next;
    }
    busy = 0;
}
