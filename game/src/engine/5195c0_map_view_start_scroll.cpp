#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/window_input.h"
struct Entity;
struct Map;
struct Player;
struct ArmyUnit;
struct BldgUnit;
struct CityUnit;
struct SpriteUnit;
struct TransientUnit;
#include "../../include/lom/types/view_cam.h"
struct __attribute__((aligned(8))) D5Vw : ViewCam {
    void view_scroll_blit(char k) __asm__("__ZN4Q7Vw16view_scroll_blitEc");
    int f518b20(int a, int b, int c, int d) __asm__("__lom_abi_9cc705f0bf");
    int f518ba0(int a, int b, int c, int d, int e, int f, int g, int h) __asm__("__lom_abi_249b687240");
    int f518540(int a) __asm__("__ZN5G11Dv10div_518540Ei");
    void map_view_start_scroll(char k);
};
void D5Vw::map_view_start_scroll(char k)
{
#ifdef __LP64__
    { volatile char kv = k; k = kv; }
#endif
    volatile int room[6];
    room[0] = 0;
    int iVar1, iVar2, iVar3, iVar4, iVar5, iVar6;
    int local_20, local_1c, local_18, local_14;
    view_scroll_blit(k);
    switch (k) {
    case 0:
        field_1bc = 0;
        field_1c4 = f1f0;
        field_1b8 = 0;
        field_1c0 = f1ec * 2 + 0x27f;
        field_1d8 = 0;
        break;
    case 1:
        iVar1 = f1f0;
        field_1c4 = iVar1;
        field_1cc = iVar1;
        iVar2 = f1ec * 2 + 0x27f;
        field_1bc = 0;
        field_1b8 = 0;
        field_1c0 = iVar2;
        field_1d4 = iVar1 * 2 + 0x17f;
        field_1c8 = f1ec + 0x27f;
        field_1d0 = iVar2;
        field_1d8 = 1;
        break;
    case 2:
        field_1bc = 0;
        field_1c4 = f1f0 * 2 + 0x17f;
        field_1b8 = f1ec + 0x27f;
        iVar2 = f1ec * 2 + 0x27f;
        field_1c0 = iVar2;
        field_1d8 = 0;
        break;
    case 3:
        field_1bc = 0;
        field_1c8 = 0;
        iVar1 = f1f0 * 2 + 0x17f;
        iVar2 = f1ec + 0x27f;
        field_1c4 = iVar1;
        field_1b8 = iVar2;
        field_1c0 = f1ec * 2 + 0x27f;
        field_1cc = f1f0 + 0x17f;
        field_1d4 = iVar1;
        field_1d0 = iVar2;
        field_1d8 = 1;
        break;
    case 4:
        field_1b8 = 0;
        field_1bc = f1f0 + 0x17f;
        field_1c4 = f1f0 * 2 + 0x17f;
        field_1c0 = f1ec * 2 + 0x27f;
        field_1d8 = 0;
        break;
    case 5:
        iVar1 = f1ec;
        field_1bc = 0;
        field_1b8 = 0;
        iVar2 = f1f0 * 2 + 0x17f;
        field_1c4 = iVar2;
        field_1d4 = iVar2;
        field_1c0 = iVar1;
        field_1cc = f1f0 + 0x17f;
        field_1c8 = iVar1;
        field_1d0 = iVar1 * 2 + 0x27f;
        field_1d8 = 1;
        break;
    case 6:
        iVar2 = f1ec;
        field_1bc = 0;
        field_1b8 = 0;
        field_1c4 = f1f0 * 2 + 0x17f;
        field_1c0 = iVar2;
        field_1d8 = 0;
        break;
    case 7:
        iVar2 = f1f0;
        field_1c4 = iVar2;
        field_1cc = iVar2;
        field_1bc = 0;
        field_1b8 = 0;
        field_1c0 = f1ec * 2 + 0x27f;
        field_1d4 = iVar2 * 2 + 0x17f;
        field_1c8 = 0;
        field_1d0 = f1ec;
        field_1d8 = 1;
        break;
    }
    iVar2 = f1fc;
    iVar3 = field_1c0 - iVar2;
    iVar4 = field_1b8 - iVar2;
    iVar1 = f200;
    iVar5 = field_1bc - iVar1;
    iVar6 = field_1c4 - iVar1;
    if (field_1d8 != 0) {
        local_20 = field_1c8 - iVar2;
        local_18 = field_1d0 - iVar2;
        local_1c = field_1cc - iVar1;
        local_14 = field_1d4 - iVar1;
    }
    if (field_1d8 == 0)
        iVar2 = f518b20(iVar4, iVar5, iVar3, iVar6);
    else
        iVar2 = f518ba0(iVar4, iVar5, iVar3, iVar6, local_20, local_1c, local_18, local_14);
    field_204 = iVar2;
    iVar2 = f518540(iVar2);
    field_208 = iVar2;
    field_20c = 0;
    f1e4 = 0;
    f1e8 = 0;
    f214 = 1;
}
