#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct G11Q8w {
    int w[8];
    int history_event_save(void *fp);
};
int G11Q8w::history_event_save(void *fp)
{
    eng_fwrite(&w[0], 4, 1, fp);
    eng_fwrite(&w[1], 4, 1, fp);
    eng_fwrite(&w[2], 4, 1, fp);
    eng_fwrite(&w[7], 4, 1, fp);
    eng_fwrite(&w[3], 4, 1, fp);
    eng_fwrite(&w[4], 4, 1, fp);
    return 1;
}
