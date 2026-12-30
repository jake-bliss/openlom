#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G2rSl {
    char p[0x34];
    char lom_gap_0[52]; char f34; char  f35; char  f36;
    void city_battle_set_wall_bytes(char a, char b, char c);
};
void G2rSl::city_battle_set_wall_bytes(char a, char b, char c)
{
    f34 = a;
    f35 = b;
    f36 = c;
}
