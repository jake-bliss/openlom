#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern int art_type_memory_bytes;
void misc_sub_80_42d430()
{
    art_type_memory_bytes = art_type_memory_bytes - 0x80;
}
