#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G11Q8 {
    int w[8];
    int history_event_load(void *fp);
};
int G11Q8::history_event_load(void *fp)
{
    eng_fread(&w[0], 4, 1, fp);
    eng_fread(&w[1], 4, 1, fp);
    eng_fread(&w[2], 4, 1, fp);
    eng_fread(&w[7], 4, 1, fp);
    eng_fread(&w[3], 4, 1, fp);
    eng_fread(&w[4], 4, 1, fp);
    return 1;
}
