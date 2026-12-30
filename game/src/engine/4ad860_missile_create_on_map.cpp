#include "../../include/lom/unit.h"
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char *);
#include "../../include/lom/direct.h"
extern char eng_dbg_file[];
void __stdcall eng_dbg_free(void *p, const char *file, int line, int z) __asm__("_lom_storm_SMemFree");
void *__stdcall eng_dbg_alloc(int, const char *, int, int) __asm__("_lom_storm_SMemAlloc");
struct Obj6 {
    ~Obj6(); virtual void scalar_dtor_slot(unsigned);
};
struct Holder6 {
    int f4;
    char lom_gap_0[4]; char p08[0x1c - 8];
    char lom_gap_1[20]; int loc1c;
    char lom_gap_2[4]; char p20[0x2c - 0x20];
    char lom_gap_3[12]; Obj6 *spr;
    Holder6();
    int rd(void *fp);
    ~Holder6(); virtual void scalar_dtor_slot(unsigned);
    virtual void vslot1();
    virtual void vslot2();
    virtual void vslot3();
    virtual void vslot4();
    virtual void vslot5();
    virtual void vslot6();
    virtual void vslot7();
    virtual void vslot8();
    virtual void vslot9();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    static void *operator new(__SIZE_TYPE__ n) { return eng_dbg_alloc(n, eng_dbg_file, 0x3ef, 0); }
    static void operator delete(void *p) { if (p) eng_dbg_free(p, eng_dbg_file, 0x3eb, 0); }
};
struct Map6 {
    int loc_index(int x, int y);
    int loc_find_id_of_class(int loc, int cls);
    int insert_entity(void *e, int loc) __asm__("__ZN3Map13insert_entityEP6Entityi");
};
struct S5c {
    int d[23];
};
struct Cls9 : Holder6 {
    char p30[0x44 - 0x30];
    char lom_gap_0[20]; S5c f44;
    char pa0[0xe4 - 0xa0];
    Obj6 *oe4;
    Obj6 *oe8;
    char pec[0x148 - 0xec];
    Cls9(const S5c *src);
    ~Cls9(); virtual void scalar_dtor_slot(unsigned);
};
struct __attribute__((aligned(8))) GS9 {
    char p[0x482c];
    char lom_gap_0[11140]; Map6 map;
    Cls9 *missile_create_on_map(const S5c *src);
};
Cls9 *GS9::missile_create_on_map(const S5c *src)
{LOM_UNSHIFTED("src/eng/4ad860_missile_create_on_map.cpp: view parted flow: V:__ZN3GS921missile_create_on_mapEPK3S5c:o:17909@src/eng/4ad860_missile_create_on_map.cpp + 0x0 as T:A6@src/eng/41a7d0_army_vslot6_41a7d0.cpp"); LOM_UNSHIFTED("src/eng/4adff0_cls9_on_place_4adff0.cpp: view parted flow: V:__ZN3GS921missile_create_on_mapEPK3S5c:o:17909@src/eng/4ad860_missile_create_on_map.cpp + 0x0 as V:__ZN3Map17loc_find_of_classEii:e:51288@src/eng/4a8330_loc_find_of_class.cpp");
    Cls9 *o = new Cls9(src);
    if (o == 0) {
        OutputDebugStringA("Insufficient memory to add missile\r\n");
        return 0;
    }
    map.insert_entity(o, src->d[0]);
    return o;
}
