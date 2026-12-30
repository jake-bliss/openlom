#include "../../include/lom/unit.h"
#include "../../include/lom/game/battle/combat_time.h"
int __cdecl army_command_argument_class(int a)
{
    switch (a) {
    case 8:
    case 9:
    case 0xb:
    case 0x11:
        return 1;
    case 2:
    case 3:
    case 6:
    case 7:
    case 0x12:
    case 0x15:
    case 0x18:
    case 0x19:
    case 0x30:
        return 0;
    case 0x13:
    case 0x14:
    case 0x1a:
        return 2;
    default:
        return -1;
    }
}
