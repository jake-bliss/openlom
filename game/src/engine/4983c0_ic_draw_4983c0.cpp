#include "../../include/lom/unit.h"
#include "../../include/lom/game/graphics/sprite_import.h"
#include "../../include/lom/lp64.h"
void G6Ic::f4983c0(lom_iptr, int)
{
    if (a0 != 0 && a8 != 0)
#ifdef __LP64__
        game_script_vm->f4d09a0(ac, LOM_SVP((int *)a10), 0);
#else
        game_script_vm->f4d09a0(ac, LOM_SVI32(a10), 0);
#endif
}
