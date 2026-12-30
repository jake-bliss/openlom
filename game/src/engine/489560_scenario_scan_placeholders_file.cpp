#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/net_ui.h"
#include "../../include/lom/types/c_tableb9call.h"
struct G5S8 { void f4a5390(void *fp); };
#ifdef __LP64__
extern int __stdcall g7_4a5390(void *fp);
#endif
struct G5GsAO : GameState { int scenario_scan_placeholders_file(char *name, unsigned a, int *b); };
int G5GsAO::scenario_scan_placeholders_file(char *name, unsigned a, int *b)
{
    void *fp = g_res.file_open_local_or_cd(name);
    if (fp == 0)
        return 0;
    eng_fread(this, 4, 1, fp);
#ifdef __LP64__
    g7_4a5390(fp);
#else
    ((G5S8 *)((char *)this + 0x482c))->f4a5390(fp);
#endif
    ((TableB9Call *)((char *)this + (29656)))->f489260(fp, a, b);
    eng_free(fp);
    return 1;
}
