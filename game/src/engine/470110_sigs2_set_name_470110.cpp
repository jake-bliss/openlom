#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
extern "C" char *strcpy(char *, const char *);
extern "C" int strcmp(const char *, const char *);
#pragma intrinsic(strcpy, strcmp)
void J1Sigs2::f470110(char *name, int h, char *cur)
{
    char buf[0x34];
    a3b4[f36c] = h;
    char *own = ((J1ResMgr5047e0 *)&g_584ae8)->f505f10();
    if (strcmp(own, cur) != 0)
        sprintf(buf, "*%s", name);
    else
        strcpy(buf, name);
    ((J1SessBase *)this)->net_add_game_name(buf);
}
