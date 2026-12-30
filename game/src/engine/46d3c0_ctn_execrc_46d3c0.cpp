#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/sigs_api.h"
#include "../../include/lom/lp64.h"
 
#define RC_PUSH(T, P) \
    do { \
        ScriptValue _v; \
        _v.tag = (T); \
        _v.i = (P); \
        GameScript *_vm = game_script_vm; \
        int _n = _vm->sp; \
        if (_n != 0) { \
            _n--; \
            _vm->sp = _n; \
            _vm->stack[_n] = _v; \
        } else { \
            _vm->throw_error(3); \
        } \
    } while (0)

void G4dsCtn::execrc(int *r, int val, int sel)
{
    if (f18 == 0)
        return;
    RC_PUSH(1, val);
    RC_PUSH(1, r[1]);
    RC_PUSH(1, sel);
    game_script_vm->exec_value(f18, LOM_GPAY(f1c));
}
