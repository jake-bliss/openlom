#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/sigs_api.h"
 
int G4dsSigs::v17()
{
    if (sigs_session == 0)
        return 0;
    v1();
    return 1;
}
