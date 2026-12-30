extern "C" void *memmove(void *, const void *, decltype(sizeof 0));
#include "../../include/lom/unit.h"
#include "../../include/lom/lom.h"
#include "j1.h"
#include "../../include/lom/direct.h"
#include "../../include/lom/lp64.h"
#ifdef __LP64__
#include "../../include/lom/uslot.h"
#endif
#define F(p, o) (*(int *)((char *)(p) + (o)))
struct J1A480130 : Map {
    int f4ede30(int, int) __asm__("__ZN4D4Ct29map_search_rings_for_free_locEij");
    int edca0(int, int, int) __asm__("__ZN4G9Ct7f4edca0Eiii");
};
struct J1O480130 {
    int f4154a0() __asm__("__ZN5ArmyH16army_count_boatsEv");
    int f415430() __asm__("__ZN5ArmyH20army_count_championsEv");
    void f415e90(int);
};
struct J1P480130 {
    J1P480130(int) __asm__("__ZN5ArmyCC1Ei");
    static void *operator new(__SIZE_TYPE__ n) { return f533864(4096, str_storm_h_path_lomse, 0x3ef, 0); }
    static void operator delete(void *p) __asm__("__Z17free_engine_blockPv");
    int f415e90(int) __asm__("__ZN5ArmyH17army_can_add_unitEi");
    int f4163a0(void *) __asm__("__ZN5ArmyH16army_append_slotEP6Slot4c");
    void f415c20(LOM_VPI, int) __asm__("__ZN5ArmyV15army_sort_slotsEP2PTi");
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
};
struct __attribute__((aligned(8))) J1U480130 {
    J1U480130() __asm__("__lom_thisret___ZN5G12St7f526e40Ev");
    ~J1U480130() __asm__("__lom_thisret___ZN5G12St7f526e90Ev");
    int unit_slot_init(int, int) __asm__("__ZN5G12Sl14unit_slot_initEij");
    char c[0x4c];
char lom_gap_0[44]; };
struct J1Rec480130 { void selection_clear() __asm__("__ZN5G12Bt15selection_clearEv"); };
struct J1Ob480130 : GameState {
    int army_add_unit_at(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int *a8, int *a9, int a10, int a11);
};
int J1Ob480130::army_add_unit_at(int a1, int a2, int a3, int a4, int a5, int a6, int a7, int *a8, int *a9, int a10, int a11)
{
    int ret = 0;
    do {
    *a8 = -1;
    *a9 = -1;
    int r = map.loc_index(a1, a2);
    char *p;
    if (a4 >= 0 && a4 < g_5cd2f0 && g_5cd2f4)
        p = (char *)g_5cd2f4 + ((lom_ix(a4 * 1000) - 0) / 1000 * 1104 + 0);
    else
        p = 0;
    if (!p)
        break;
    char *s = (char *)this;
    J1P480130 *e = 0;
    if (F(&g_5a8078, local_player_record_index << 10) == 3) {
        int t = ((J1A480130 &)map).f4ede30(r, F(p, 40) & 0x1c0000);
        if (t >= 0)
            r = t;
        if (a3 == F(this, 2712))
            s = (char *)this + (2568);
        else if (a3 == F(this, 5128))
            s = (char *)this + (4984);
        else
            break;
        if (a11 < 0) {
            int u = ((J1O480130 *)s)->f4154a0();
            int k = ((J1O480130 *)s)->f415430();
            int cnt = F(s, 152) - u - k;
            if (F(p, 404) > 0 && (F(p, 40) & 0x80000) && !(F(p, 40) & 0x140000))
                break;
            if (F(p, 64) >= 0) {
                if (k >= 3)
                    break;
            } else if (cnt >= 9)
                break;
            if (F(s, 152) >= 15)
                break;
        }
    } else {
        int v = map.loc_find_id_of_class(r, 0);
        *a8 = v;
        e = (J1P480130 *)find(v, 0);
        if (e) {
            if (F(e, 144) == a3 && e->f415e90(a4))
                goto have;
            int q = ((J1A480130 &)map).edca0(r, a3, a4);
            if (q != r) {
                int w = map.loc_find_id_of_class(q, 0);
                *a8 = w;
                e = (J1P480130 *)find(w, 0);
            }
        }
    have:
        s = (char *)a4;
    }
    if (!e) {
        e = new J1P480130(a3);
        if (!e) {
            OutputDebugStringA("Insufficient memory to add army\r\n");
            break;
        }
        int v = map.insert_entity((Entity *)LOM_PARG(e), r);
        *a8 = v;
        if (v == -1) {
            OutputDebugStringA("AddSprite failed (army)\r\n");
            break;
        }
        F(e, 2204) = r;
    }
    {
    J1U480130 L;
    int fl = 1;
    if (F(&g_5a8078, local_player_record_index << 10) == 3)
        F(&L, 56) = g_5d3344;
    else
        F(&L, 56) = next_object_uid;
    if (!L.unit_slot_init(a4, a10))
        break;
    next_object_uid++;
    if (F(&g_5a8078, local_player_record_index << 10) == 3)
        g_5d3344++;
    *a9 = e->f4163a0(&L);
    (*(long *)((char *)&L + (48))) = 0;
    (*(long *)((char *)&L + (40))) = 0;
    (*(long *)((char *)&L + (32))) = 0;
    if (a6 != -1) {
        lom_cst(8, &((*(int *)((char *)(e) + (136)))),  (a6));
        e->v11();
    }
    if (*a9 < 0)
        break;
    if (F(&g_5a8078, local_player_record_index << 10) == 3) {
        if (a11 >= 0)
            *((char *)e + (2360)) = (char)a11;
        else {
            *((char *)e + (2360)) = *(char *)(s + (152));
#ifdef __LP64__
            lom_urow_copy(lom_urow(s, F(s, 152)), &L, 1);
#else
            memcpy(s + F(s, 0x4c) * 0x4c + 0xc4, &L, 0x4c);
#endif
            F(s, 152)++;
        }
        if (F(s, 144) == F(&g_5a7d90, local_player_record_index << 10)) {
            ((J1Rec480130 *)((char *)&g_5a7d90 + (local_player_record_index << 10)))->selection_clear();
            ((J1Vq *)game_script_vm)->f4d05e0(*(unsigned *)&select_army_proc, LOM_SVSTORED(select_army_proc_payload));
        }
    } else {
        e->f415c20(0, -1);
        int n = F(e, 152);
        if (*a9 < n && F(e, (lom_ix ( ( ( *a9 + 3) * 0x4c) ) - 228 ) / 76 * 120 + 440 ) == F(&L, 56)) {
        } else {
            for (int i = 0; i < n; i++) {
                if (F(e, ( lom_ix ( ( 0xe4 + i * 0x4c) ) - 228 ) / 76 * 120 + 440 ) == F(&L, 56)) {
                    *a9 = i;
                    break;
                }
            }
        }
    }
    if (a3 >= 0 && a3 < 0x10) {
        char *t = (char *)this + ( 32256 ) + a3 * LOM_PLSTRIDE;
        F(t, 5920) |= 0x40;
    }
    ret = 1;
    }
    } while (0);
    return ret;
}
