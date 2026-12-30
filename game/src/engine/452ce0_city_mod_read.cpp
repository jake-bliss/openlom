#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T452ce0 {
    int f00;
    char b04[0x14];
    int f18, f1c, f20;
    int city_mod_read(void *fp);
};
int T452ce0::city_mod_read(void *fp)
{
    if (eng_fread(this, 4, 1, fp) != 1)
        return 0;
    if (eng_fread(b04, 0x14, 1, fp) != 1)
        return 0;
    if (eng_fread(&f18, 4, 1, fp) != 1)
        return 0;
    if (eng_fread(&f1c, 4, 1, fp) != 1)
        return 0;
    return eng_fread(&f20, 4, 1, fp) == 1;
}
