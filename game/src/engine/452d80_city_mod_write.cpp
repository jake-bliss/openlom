#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct T452d80 {
    int f00;
    char b04[0x14];
    int f18, f1c, f20;
    int city_mod_write(void *fp);
};
int T452d80::city_mod_write(void *fp)
{
    if (eng_fwrite(this, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(b04, 0x14, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&f18, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(&f1c, 4, 1, fp) != 1)
        return 0;
    return eng_fwrite(&f20, 4, 1, fp) == 1;
}
