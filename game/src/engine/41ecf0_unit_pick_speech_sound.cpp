#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
int __cdecl h53a110(void);
struct Self {
    int unit_pick_speech_sound(int id);
};
int Self::unit_pick_speech_sound(int id)
{
    if (id == 0x17)
        return (&PF(this, int, 860))[h53a110() * PF(this, int, 900) / 0x8000];
    if (id == 0x18)
        return (&PF(this, int, 904))[h53a110() * PF(this, int, 944) / 0x8000];
    if (id == 0x19)
        return (&PF(this, int, 948))[h53a110() * PF(this, int, 988) / 0x8000];
    return -1;
}
