#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
extern char str_mode_wb[];
extern int g_586770, g_586774, g_586778, ambient_volume_setting, g_586784, g_5d20bc;
void *__cdecl f539610(char *name, char *mode);
struct CfgEl { int a; char lom_gap_0[4]; int  b; void *c; };
struct G5GsAF : GameState { int config_save(); };
int G5GsAF::config_save()
{
    void *fp = f539610("lom.cfg", str_mode_wb);
    if (fp == 0)
        return 0;
    eng_fwrite(&g_586770, 4, 1, fp);
    eng_fwrite(&g_586774, 4, 1, fp);
    eng_fwrite(&g_586778, 4, 1, fp);
    eng_fwrite(&ambient_volume_setting, 4, 1, fp);
    if (*(CfgEl **)((char *)this + (336)) != 0) {
        eng_fwrite((char *)this + (332), 4, 1, fp);
        CfgEl *arr = *(CfgEl **)((char *)this + (336));
        for (int i = 0; i < *(int *)((char *)this + (332)); i++)
            (LOM_UNSHIFTED("src/eng/487220_config_save.cpp:20: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite(&arr[i].b, 4, 1, fp));
    }
    (LOM_UNSHIFTED("src/eng/487220_config_save.cpp:22: io: file image of 4 bytes holds pointers (8 native)"), eng_fwrite((char *)this + 0x28, 4, 1, fp));
    eng_fwrite((char *)&g_5a8080 + local_player_record_index * 0x400, 4, 1, fp);
    eng_fwrite((char *)this + 8, 0x10, 1, fp);
    eng_fwrite(&g_586784, 4, 1, fp);
    eng_fwrite(lom_gv_5aa258, 4, 1, fp);
    eng_fwrite(&g_5d20bc, 4, 1, fp);
    eng_free(fp);
    return 1;
}
