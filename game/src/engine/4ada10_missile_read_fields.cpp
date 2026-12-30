#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Self : PathMark {
    int missile_read_fields(void *fp);
};
int Self::missile_read_fields(void *fp)
{
    PathMark::read(fp);
    eng_fread(&PF(this, int, 136), 1, 0x5c, fp);
    eng_fread(&PF(this, int, 228), 1, 4, fp);
    eng_fread(&PF(this, int, 232), 1, 4, fp);
    eng_fread(&PF(this, int, 236), 1, 4, fp);
    eng_fread(&PF(this, int, 240), 1, 4, fp);
    eng_fread(&PF(this, int, 244), 1, 4, fp);
    eng_fread(&PF(this, int, 248), 1, 4, fp);
    eng_fread(&PF(this, int, 252), 1, 4, fp);
    eng_fread(&PF(this, int, 256), 1, 4, fp);
    eng_fread(&PF(this, int, 260), 1, 4, fp);
    eng_fread(&PF(this, int, 264), 1, 4, fp);
    return 1;
}
