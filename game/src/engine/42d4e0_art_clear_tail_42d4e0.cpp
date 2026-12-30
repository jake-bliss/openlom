#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
void __fastcall fx_set_free(void *) __asm__("__ZN6G1DImp11fx_set_freeEv");
void __fastcall art_clear_tail_42d4e0(void *p)
{
    fx_set_free(p);
}
