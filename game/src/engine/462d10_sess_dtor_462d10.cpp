#include "../../include/lom/unit.h"
struct __attribute__((aligned(8))) G3EEl {
    char p[0x10];
    ~G3EEl() __asm__("__lom_thisret___Z7op_noopP10GameScript");
char lom_gap_0[8]; };
struct __attribute__((aligned(8))) G3ESess {
    char p[0x5e4];
    char lom_gap_0[332]; G3EEl arr[10];
    void lst_clear_groups() __asm__("__ZN5G6Lst16lst_clear_groupsEv");
    ~G3ESess();
};
G3ESess::~G3ESess()
{
    lst_clear_groups();
}
