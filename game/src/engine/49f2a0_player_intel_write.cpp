#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
int G7Att::player_intel_write(void *fp)
{
    eng_fwrite(this, 0x28, 1, fp);
    eng_fwrite(w, 0x34, 1, fp);
    eng_fwrite(&f5c, 4, 1, fp);
    eng_fwrite(&f60, 4, 1, fp);
    return 1;
}
