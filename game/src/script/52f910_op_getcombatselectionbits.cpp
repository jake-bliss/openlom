#include "../../include/lom/unit.h"
#include "../../include/lom/game/script/ops_w4a_p1.h"
void __cdecl op_getcombatselectionbits(GameScript *vm)
{
    int owner = g_5a7d90[local_player_record_index].f0;
    char *b = (char *)&g_584ae8 + local_player_record_index * 0x400;
    if (*(int *)(b + (146212)) != 3) {
        vm->set_error_message(g_5743c4);
        return;
    }
    unsigned bits = 0;
    for (Entity *e = ((W4a1B4fbe60 *)map_entity_table)->f4fbe60(0, 0); e != 0; e = ((W4a1B4fbe60 *)map_entity_table)->f4fbe60(e, 0)) {
        if (!((W4a1B421840 *)e)->f407d50() && *(int *)((char *)e + (144)) == owner && (*(unsigned char *)((char *)e + (96)) & 0x20))
            bits |= 1 << *(unsigned char *)((char *)e + (2360));
    }
    VM_PUSH_LOCALVAL(vm, 1, bits);
}
