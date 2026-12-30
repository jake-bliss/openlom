#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
int __stdcall save_header_write(void *fp, char *a, char *b)
{
    int h = 0xa4;
    if (eng_fwrite(&h, 4, 1, fp) != 1)
        return 0;
    if (eng_fwrite(a, 0xa4, 1, fp) != 1)
        return 0;
    return eng_fwrite(b, 0x240, 1, fp) == 1;
}
