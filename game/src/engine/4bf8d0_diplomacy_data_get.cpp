#include "../../include/lom/unit.h"
#include "../../include/lom/game/net/turn_sync.h"
int G8Cm::diplomacy_data_get(int k, int *o)
{
    switch (k) {
    case 0:
        *o = *(int *)((char *)this + (16));
        return 1;
    case 1:
        *o = *(int *)((char *)this + (20));
        return 1;
    case 2:
        *o = *(int *)((char *)this + (24));
        return 1;
    case 3:
        *o = *(int *)((char *)this + (28));
        return 1;
    case 4:
        *o = *(int *)((char *)this + (32));
        return 1;
    case 5:
        *o = *(int *)((char *)this + (36));
        return 1;
    case 6:
        *o = *(int *)((char *)this + (40));
        return 1;
    case 7:
        *o = *(int *)((char *)this + (44));
        return 1;
    case 8:
        *o = *(int *)((char *)this + (48));
        return 1;
    default:
        return 0;
    }
}
