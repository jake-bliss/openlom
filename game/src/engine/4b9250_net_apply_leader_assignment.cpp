#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
extern char g_5cd358[];
struct N9Pr { int a, b; }; void __stdcall net_apply_leader_assignment(int *p)
{
    ((G8Cn *)&g_5cd358)->net_assign_leader(((N9Pr *)p)->a, ((N9Pr *)p)->b);
}
