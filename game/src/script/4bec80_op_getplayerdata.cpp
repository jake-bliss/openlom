#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2c.h"
#include "../../include/lom/engplayer.h"
#include "../../include/lom/game/script/ops_w2d_p2.h"
#include "../../include/lom/lp64.h"
void __cdecl op_getplayerdata(GameScript *vm)
{
    LOM_SLOT_DECL(vm)
    struct Fr {
        int y; int  x;
        float fa; float  fb;
        ScriptValue v;
    } f;
    EngPlayer *pl_;
    GameScript *g = vm;
    int *po = LOM_SLOT_ADDR(vm);
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.x, (int *)&f.fb, &f.fa))
        goto err;
    f.v = ((W2c1VM *)g)->pop_raise_inline();
    if (!script_value_decode(&f.v, &f.y, (int *)&f.fa, &f.fb))
        goto err;
    if (!fetch_player(g, &pl_))
        return;
    if (!((B4bddd0_d2 *)pl_)->player_resource_get(f.x, f.y, po)) {
        g->set_error_message(msg_invalid_parameters);
        *po = 0;
    }
    VM_PUSH_LOCALVAL(g, 2, *po);
    return;
err:
    g->throw_error(0xe);
}
