#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Self {
    int art_node_save(void *fp);
};
int Self::art_node_save(void *fp)
{
    if (eng_fwrite(this, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&PF(this, int, 4), 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&PF(this, int, 0xc), 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&PF(this, int, 8), 4, 1, fp) != 1)
        return 0;
    return eng_fwrite(&PF(this, int, 0x10), 4, 1, fp) == 1;
}
