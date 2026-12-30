#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/direct.h"
G4CSndD::~G4CSndD()
{
    sound_memory_bytes = sound_memory_bytes - 0x13b8;
    ((G4CSndObj *)this)->sound_manager_shutdown();
    DeleteCriticalSection(cs);
}
