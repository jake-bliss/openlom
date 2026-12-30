#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);
#include "../../include/lom/direct.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/app_obj.h"
struct __attribute__((aligned(8))) G10Tk : AppObj {
    void f4fe030() __asm__("__ZN4E3Ui20ui_hover_post_4fe030Ev");
    void tick_4fe1b0();
};
void G10Tk::tick_4fe1b0()
{
    if (GetTickCount() - field_22ec8 > field_22ec4)
        f4fe030();
}
