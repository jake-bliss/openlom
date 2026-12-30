#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct D2Td {
    int f00;
    void *p;
    void f530ac0();
};
extern D2Td enum_files_list;
extern void __cdecl f53bce0(void *p);
void __cdecl tl_free_stub()
{
    enum_files_list.f530ac0();
}
void D2Td::f530ac0()
{
    if (p != 0)
        f53bce0(p);
}
