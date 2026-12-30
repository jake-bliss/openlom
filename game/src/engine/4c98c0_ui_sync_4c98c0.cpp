#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/terrain.h"
int f4c98c0(void)
{
    if (game_script_vm == 0)
        return 0;
    char *p = f4c9920();
    ((G9Ui *)game_script_vm)->f4d5b70(p);
    ((G9Ui *)game_script_vm)->f4d5bc0(p);
    return 1;
}
