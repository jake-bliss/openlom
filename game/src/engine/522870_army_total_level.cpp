#include "../../include/lom/unit.h"
#include "../../include/lom/types/c_g11id.h"
struct __attribute__((aligned(8))) G11El : G11Id {
    char pad[0x4c];
char lom_gap_0[44]; };
struct __attribute__((aligned(8))) G11Sc {
    char pad[0x28];
    char lom_gap_0[40]; int w28;
    char lom_gap_1[4]; char pad1[0x4c - 0x2c];
    char lom_gap_2[32]; int n;
    char lom_gap_3[4]; char pad2[0xc4 - 0x50];
    char lom_gap_4[108]; G11El arr[8];
    int army_total_level();
};
int G11Sc::army_total_level()
{
    int s = 0;
    for (int i = 0; i < n; i++)
        s += arr[i].f5228b0(w28, i);
    return s;
}
