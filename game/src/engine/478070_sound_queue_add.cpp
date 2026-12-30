#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
int G4CVec::sound_queue_add(lom_iptr v)
{
    int i;
    sound_queue_memory_bytes += 4;
    i = cnt;
    if (i >= cap) {
        sound_queue_memory_bytes -= 4;
        return -1;
    }
    if (data == 0) {
        sound_queue_memory_bytes -= 4;
        return -1;
    }
    data[i] = v;
    cnt = cnt + 1;
    sound_queue_memory_bytes -= 4;
    return i;
}
