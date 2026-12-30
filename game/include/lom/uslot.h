#ifndef LOM_USLOT_H
#define LOM_USLOT_H
#include "lp64.h"
#ifdef __LP64__
extern "C" long lom_uslot_off(int i);
extern "C" long lom_slot_in(int vc5);
extern "C" int lom_unit_count(void *u);
extern "C" int lom_unit_realid(void *u);
extern "C" int lom_unit_cur(void *u);
#define LOM_UCUR(u) lom_unit_cur((void *)(u))
#define LOM_UCOUNT(u) lom_unit_count((void *)(u))
#define LOM_UREALID(u) lom_unit_realid((void *)(u))
#define LOM_USLOT(i) lom_uslot_off(i)
#define LOM_UOFF(k) ((int)lom_uslot_off(k) - 0xc4)
#define LOM_UOFF0 LOM_UOFF(0)
#define LOM_ROWSTEP ((int)lom_slot4c_stride())
#define LOM_ROWF(off, o) (off) + 0xc4 + (int)lom_slot_in((o) - 0xc4)
#define LOM_ROWW(vc5, p, i, rel) (*lom_uword(lom_urow((char *)(p), (i)), (rel)))
#define LOM_USLOTF(i, o) (lom_uslot_off(i) + lom_slot_in((o) - 0xc4))
#define LOM_UBACK(p, rel, vc5) ((char *)(p) - lom_slot_in(rel))
inline char *lom_urow(void *army, int i) {LOM_UNSHIFTED("src/eng/4066e0_player_armies_strength.cpp: view unknown step: A:__Z8lom_urowPvi@src/eng/4066e0_player_armies_strength.cpp:0 + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp"); LOM_UNSHIFTED("src/eng/413550_army_tu_413550.cpp: view unknown step: A:__Z8lom_urowPvi@src/eng/413550_army_tu_413550.cpp:0 + 0x0 as A:__ZN5G12Sl21unit_get_figure_groupEv:t"); ({ static char lom_h; if (!lom_h) { lom_h = 1; lom_refused( LOM_VIEW_uslot_21 ); } }); return (char *)army + lom_uslot_off(i); }
inline char *lom_urow_step(void *row, long n) {LOM_UNSHIFTED("src/eng/4066e0_player_armies_strength.cpp: view unknown step: A:__Z13lom_urow_stepPvl@src/eng/4066e0_player_armies_strength.cpp:0 + 0x0 as T:D2Pq@src/eng/522080_ev_pop_522080.cpp"); ({ static char lom_h; if (!lom_h) { lom_h = 1; lom_refused( LOM_VIEW_uslot_22 ); } }); return (char *)row + n * lom_slot4c_stride(); }
inline int *lom_uword(void *row, int rel) {  LOM_VIEW_uslot_23 return (int *)((char *)row + lom_slot_in(rel)); }
inline void **lom_uref(void *row, int rel) {({ static char lom_h; if (!lom_h) { lom_h = 1; lom_refused( LOM_VIEW_uslot_24 ); } }); return (void **)((char *)row + lom_slot_in(rel)); }
inline void lom_urow_copy(void *d, const void *s, long n) {  LOM_VIEW_uslot_25 __builtin_memmove(d, s, (unsigned long)(n * lom_slot4c_stride())); }
#else
#define LOM_UBACK(p, rel, vc5) vc5
#define LOM_UCOUNT(u) (*(int *)((char *)(u) + 0x4c))
#define LOM_UREALID(u) (*(int *)((char *)(u) + 0x28))
#define LOM_UCUR(u) (*(int *)((char *)(u) + 0x50))
#define LOM_USLOT(i) (0xc4 + (i) * 0x4c)
#define LOM_UOFF(k) k * 0x4c
#define LOM_UOFF0 0
#define LOM_ROWSTEP 0x4c
#define LOM_ROWF(off, o) off + o
#define LOM_ROWW(vc5, p, i, rel) (vc5)
#define LOM_USLOTF(i, o) ((i) * 0x4c + (o))
#endif
#define USLOT(p, i) ((char *)(p) + LOM_USLOT(i))
#endif
