#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/lp64.h"
extern "C" void *__stdcall f533864(int, const char *, int, int);
struct J1E12 {
    int a, b;
    lom_iptr c;
    J1E12() __asm__("__lom_thisret___ZN6G3CTri18triple_init_462c60Ev");
    ~J1E12() __asm__("__lom_thisret___ZN8G3CHold813release_obj_8Ev");
    static void *operator new[](__SIZE_TYPE__ n) { return f533864(LOM_SZ32(n), str_storm_h_path_lomse, 0x3fa, 0); }
    static void operator delete[](void *p) { if (p) f53385e(p, str_storm_h_path_lomse, 0x3f6, 0); }
};
struct J1Ob485670 {
    char p0[0x1c];
    char lom_gap_0[28]; int f1c;
    char lom_gap_1[4]; char p20[8];
    char lom_gap_2[8]; int f28;
    char lom_gap_3[4]; char p2c[4];
    char lom_gap_4[4]; unsigned f30;
    char lom_gap_5[4]; char p34[0x1a];
    char lom_gap_6[24]; short cnt;
    J1E12 *f50;
    int f54;
    J1VDel *f58;
    int f5c;
    unsigned f407d60() __asm__("__ZN4G1BT17army_is_retreatedEv");
    int f50c7f0() __asm__("__ZN1T17tsprite_all_readyEv");
    void f50c830() __asm__("__ZN4Self32tsprite_instantiate_dungeon_armyEv");
    lom_uptr f50c500() __asm__("__ZN4Self22tsprite_query_map_fileEv");
};
#ifdef __LP64__
extern int __stdcall g7_4a5390(void *fp);
#endif
struct J1Map485670 : Map {
    int f4a6f60(int, int) __asm__("__ZN7M4a6f6020map_nearest_free_locEii");
    void f4a5390(void *);
    void f4a6dd0(J1Ob485670 *, int, int) __asm__("__ZN3Map11move_entityEP6Entityii");
};
struct J1Idx485670 {
    J1Ob485670 *f4f6e70(void *) __asm__("__ZN7TableB96load_bEPv");
};
struct J1Rm485670 {
#ifdef __LP64__
    void *f4fe6e0(char *) __asm__("__ZN5G10Op21file_open_local_or_cdEPc");
#else
    void *f4fe6e0(unsigned);
#endif
};
struct __attribute__((aligned(8))) J1Ar485670 {
    char p[0x48];
    char lom_gap_0[72]; int f48;
};
struct J1G485670 : GameState {
    int units_load_485670(J1Ob485670 *ob, int flag);
    void f483be0(J1Ob485670 *) __asm__("__ZN5G5GsG17map_delete_entityEP4G5VE");
    J1Ar485670 *f485080(int, int) __asm__("__ZN9GameState11lookup_armyEii");
};
extern "C" void f5394d0(void *);
extern "C" void __stdcall f539eb0(void *, int, int, void *);
extern "C" void __stdcall f539ff0(void *, int, int, void *, void *);
extern "C" void f462c60(void);
extern "C" void f462c80(void);
int J1G485670::units_load_485670(J1Ob485670 *ob, int flag)
{LOM_UNSHIFTED("src/eng/45b550_combat_init_45b550.cpp: view parted flow: T:E1Sv@src/eng/453ad0_load_state_453ad0.cpp + 0x0 as A:__ZN9J1G48567017units_load_485670EP10J1Ob485670i:0"); LOM_UNSHIFTED("src/eng/485670_units_load_485670.cpp: view parted flow: A:__ZN9J1G48567017units_load_485670EP10J1Ob485670i:0 + 0x0 as T:T47cb00@src/eng/47cb00_cls7_tu_47cb00.cpp");
    J1E12 t[10];
    if (!ob)
        return 0;
    if (ob->f407d60())
        return 0;
    if (ob->f50c7f0())
        return 0;
    if (!flag && (ob->f30 & 0x80) && !ob->f50c7f0())
        return 0;
    J1Ob485670 *orig = ob;
    short *pc = &ob->cnt;
    for (int i = 0; i < 10; i++) {
        if (*pc > i) {
#ifdef __LP64__
            J1E12 *s = ob->f50 + i;
#else
            J1E12 *s = (J1E12 *)((char *)ob->f50 + i * 12);
#endif
            t[i] = *s;
            s->c = 0;
        } else {
            t[i].a = -1;
            t[i].b = 0;
            t[i].c = 0;
        }
    }
    unsigned *pf = &ob->f30;
    if (!(*pf & 0x100) && ob->f58 == 0)
        ob->f50c830();
    J1Map485670 *map = (J1Map485670 *)&this->map;
    int v2c = map->f4a6f60(ob->f1c, 0x40000);
    J1E12 *pt = t;
    int j = 0;
    do {
        lom_uptr path = ob->f50c500();
        if (ob != orig)
            f483be0(ob);
#ifdef __LP64__
        void *fp = ((J1Rm485670 *)&g_584ae8)->f4fe6e0(LOM_I2P(char *, path));
#else
        void *fp = ((J1Rm485670 *)&g_584ae8)->f4fe6e0(path);
#endif
        if (!fp)
            return 0;
        f5397f0(this, 4, 1, fp);
#ifdef __LP64__
        g7_4a5390(fp);
#else
        map->f4a5390(fp);
#endif
        J1Ob485670 *found = ((J1Idx485670 *)&this->map.table)->f4f6e70(fp);
        f5394d0(fp);
        if (!found)
            break;
        int hit = 0, skip = 0, k = 0;
        for (; k < 10; k++) {
            if (found->f54 == t[k].a) {
                hit = 1;
                if (pt->b != 0 || t[k].c != 0)
                    skip = 1;
                break;
            }
        }
        if (!skip) {
            map->f4a6dd0(found, found->f1c, v2c);
            found->f50c830();
            if (!hit) {
                for (k = 0; k < 10 && t[k].a >= 0; k++)
                    ;
            }
            if (k < 10) {
                t[k].a = found->f54;
                t[k].c = (lom_iptr)found->f58;
            } else if (found->f58)
                lom_delete(found->f58);
            found->f58 = 0;
        }
        ob = found;
        pt++;
        j++;
    } while (j < 10);
    ob = orig;
    ob->f30 |= 0x400;
    if (ob->f50) {
        delete[] ob->f50;
        ob->f50 = 0;
    }
    *pc = 0;
    int last = 9;
    while (last >= 0 && t[last].a < 0)
        last--;
    if (last >= 0) {
        int n = last + 1;
        *pc = (short)n;
        J1E12 *arr = new J1E12[n];
        ob->f50 = arr;
        for (int k = 0; k < *pc; k++) {
            ob->f50[k] = t[k];
            t[k].c = 0;
        }
    }
    J1Ar485670 *r = f485080(ob->f28, 0x2f);
    if (r)
        ob->f5c = lom_cld(8, &(r->f48));
    return 1;
}
