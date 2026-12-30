#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Att::player_intel_read(void *fp)
{
    eng_fread(this, 0x28, 1, fp);
    eng_fread(w, 0x34, 1, fp);
    eng_fread(&f5c, 4, 1, fp);
    eng_fread(&f60, 4, 1, fp);
    return 1;
}
