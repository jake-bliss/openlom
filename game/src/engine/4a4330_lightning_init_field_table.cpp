#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
struct G7P2 {
    int a, b;
};
void __cdecl lightning_init_field_table()
{
    G7P2 *t = (G7P2 *)&lightning_field_defs;
    t[0].a = 0;
    t[0].b = 0;
    t[1].a = 4;
    t[1].b = 0;
    t[2].a = 8;
    t[2].b = 0;
    t[3].a = 12;
    t[3].b = 0;
    t[4].a = 16;
    t[4].b = 0;
    t[5].a = 20;
    t[5].b = 0;
    t[6].a = 24;
    t[6].b = 0;
    t[7].a = 28;
    t[7].b = 0;
    t[8].a = 32;
    t[8].b = 0;
    t[9].a = 36;
    t[9].b = 0;
    t[10].a = 40;
    t[10].b = 0;
    t[11].a = 44;
    t[11].b = 2;
    t[12].a = 48;
    t[12].b = 0;
    t[13].a = 52;
    t[13].b = 0;
    t[14].a = 56;
    t[14].b = 0;
    t[15].a = 60;
    t[15].b = 2;
    t[16].a = 61;
    t[16].b = 2;
    t[17].a = 62;
    t[17].b = 2;
    t[18].a = 63;
    t[18].b = 2;
    t[19].a = 64;
    t[19].b = 2;
    t[20].a = 65;
    t[20].b = 2;
    t[21].a = 66;
    t[21].b = 2;
    t[22].a = 67;
    t[22].b = 2;
    t[23].a = 68;
    t[23].b = 0;
    t[24].a = 72;
    t[24].b = 7;
    t[25].a = 80;
    t[25].b = 0;
    t[26].a = 84;
    t[26].b = 0;
    t[27].a = 0;
    t[27].b = -1;
}
