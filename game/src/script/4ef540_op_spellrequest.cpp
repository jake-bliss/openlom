#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w2a.h"
#ifdef __LP64__
#include "../../include/lom/lp64.h"
extern "C" void lom_spell_push(void *nl, const void *src, int tag, unsigned long val);
#endif
void __cdecl op_spellrequest(GameScript *vm)
{
    ScriptValue v = vm->pop_inline();
    if ((unsigned char)v.tag)
#ifdef __LP64__
        lom_spell_push(spell_request_queue, spell_cast_data, (int)v.tag, LOM_SVV(v).v);
#else
        ((W2Sp *)spell_request_queue)->spell_queue_add_request(spell_cast_data, v);
#endif
}
