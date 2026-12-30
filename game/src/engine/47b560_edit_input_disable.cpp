#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/rnstate.h"
#ifdef __LP64__
void G4CB6::edit_input_disable()
{
    ((LomRnState *)this)->on = 0;
}
#else
void G4CB6::edit_input_disable()
{
    a = 0;
}
#endif
