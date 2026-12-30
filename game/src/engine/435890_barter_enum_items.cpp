#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/barter.h"
#include "../../include/lom/lp64.h"
int __cdecl g2a_pack_432ae0(int a, int b, int c, int d) __asm__("__Z16barter_pack_itemiiii");
void G2aBarter::barter_enum_items(G2aVm *vm, int pid, unsigned tag, lom_svpay payload)
{
    int side;
    if (pid == f8)
        side = 1;
    else if (pid == fc)
        side = 0;
    else
        return;
    int i = 0;
    char *q = &it[side * 7].t;
    for (; i < 7; i++, q += 6) {
        char c = *q;
        if (c != 0) {
            G2aBItem *p = (G2aBItem *)(q - 4);
            ScriptValue _v;
            _v.i = g2a_pack_432ae0(c, p->v, p->v, p->u);
            _v.tag = 1;
            int _n = vm->sp;
            if (_n != 0) {
                _n--;
                vm->sp = _n;
                vm->stack[_n] = _v;
            } else {
                vm->throw_error(3);
            }
            vm->f4d05e0(tag, payload);
            int done = vm->exit_flag;
            vm->exit_flag = vm->quit_flag;
            if (done)
                return;
        }
    }
}
