#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) unsigned __stdcall GetDriveTypeA(const char *);
#include "../../include/lom/direct.h"
extern "C" char *__cdecl f53b850(char *, int);
extern "C" int __cdecl f53b7b0(const char *);
extern "C" int __cdecl f53af20(const char *, unsigned *);
extern char str_lomse_dat[];
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct D1Cd2 : AppObj {
    int __fastcall cd_check();
};
int D1Cd2::cd_check()
{
    char cwd[260];
    unsigned fi[70];
    if (field_110 != 0) {
        f53b850(cwd, 0x104);
        f53b7b0(field_110);
        int h = f53af20(str_lomse_dat, fi);
        if (h == -1) {
        }
        if (GetDriveTypeA(0) < 5) {
        }
        f53b7b0(cwd);
        return 1;
    }
    return 0;
}
