#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
void G4CSndObj::sound_subtract_buffer_bytes(G4CSn *p)
{
    unsigned c[5];
    c[0] = 0x14;
    if (p->caps(c) != 0) {
        OutputDebugStringA("GetCaps failed!\r\n");
        return;
    }
    sound_memory_bytes = sound_memory_bytes - c[2];
}
