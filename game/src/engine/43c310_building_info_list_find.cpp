#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct __attribute__((aligned(8))) Rec58b {
    char p[0x26];
    char lom_gap_0[36]; short s26;
    int f28; int  f2c;
    char p30[0x58 - 0x30];
char lom_gap_1[12]; };
struct Rec58bArr {
    int cap, count;
    Rec58b *arr;
    int building_info_list_find(int a1, int s, int x, int y);
};
int Rec58bArr::building_info_list_find(int, int s, int x, int y)
{
    for (int i = 0; i < count; i++)
        if (arr[i].s26 == s && arr[i].f28 == x && arr[i].f2c == y)
            return i;
    return -1;
}
