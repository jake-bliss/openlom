#include "../../include/lom/lp64.h"
#if defined(__LP64__) && !defined(LOM_NO_LAYOUTMAP)
#include "layoutmap_rt.h"
#else
#define LOM_PFOFF(p, T, o) (o)
#undef LOM_VOFF
#ifdef LOM_CANON
template <class T> constexpr long lom_cvoff(long o) { return o; }
#define LOM_VOFF(T, o) lom_cvoff<T>(o)
template <class T> inline T *lom_kind(T *p, const char *) { return p; }
#undef LOM_IWSELF
#undef LOM_IWARR
#undef LOM_IW
#undef LOM_IWB
struct lom_cwany {
    char *a;
    int w;
    operator long() const { return w == 8 ? *(long *)a : (long)*(int *)a; }
    long operator=(long v) const
    { LOM_VIEW_prelude_20
        if (w == 8)
            *(long *)a = v;
        else
            lom_cst(8, &(*(int *)a),  ((int)v));
        return v;
    }
};
template <int W> struct lom_cwt { typedef lom_cwany t; static t at(char *a, int w) { return lom_cwany{a, w}; } };
template <> struct lom_cwt<4> { typedef int &t; static t at(char *a, int) {  LOM_VIEW_prelude_29 return *(int *)a; } };
template <> struct lom_cwt<8> { typedef long &t; static t at(char *a, int) {  LOM_VIEW_prelude_30 return *(long *)a; } };
template <class V> constexpr int lom_cwkind(long) { return 8; }
template <class V> constexpr int lom_cwide(long) { return 8; }
template <int W> inline typename lom_cwt<W>::t lom_cwat(char *a, int w) { return lom_cwt<W>::at(a, w); }
template <class V> inline V *lom_civ(V *p) { return p; }
template <class V> inline V *lom_civ(V &v) { return &v; }
template <class T> struct lom_cview { typedef T t; };
template <class T> struct lom_cview<T *> { typedef T t; };
#define LOM_CV(s) lom_cview<decltype(s)>::t
#define LOM_IWSELF(V, name, init) V *name = (V *)(init)
#define LOM_IWARR(V, name, n) V name
#define LOM_IW(s, i) lom_cwat<lom_cwkind<LOM_CV(s)>(__builtin_constant_p(i) ? (i) * 4 : -1)>((char *)lom_civ(s) + lom_cvoff<LOM_CV(s)>((i) * 4), lom_cwide<LOM_CV(s)>((i) * 4))
#define LOM_IWB(s, i) ((char *)lom_civ(s) + lom_cvoff<LOM_CV(s)>((i) * 4))
#else
#define LOM_VOFF(T, o) (o)
#endif
#define LOM_PFU(p, T, o) (*(T *)((char *)(p) + (o)))
#endif
#define __try if (1)
#define __except(filter) else if (((void)(filter)), 0)
static inline int lom_sz32_fn(__SIZE_TYPE__ n)
{ LOM_VIEW_prelude_51
    if (n > 0xffffffffu)
        __builtin_trap();
    return (int)(unsigned)n;
}
#ifdef __cplusplus
template <class T> inline auto lom_delete_(T *p, int) -> decltype(p->scalar_dtor_slot(0u), void()) { if (p) p->scalar_dtor_slot(1u); }
template <class T> inline void lom_delete_(T *p, long) { delete p; }
template <class T> inline auto lom_destroy_(T *p, int) -> decltype(p->scalar_dtor_slot(0u), void()) { p->scalar_dtor_slot(0u); }
template <class T> inline void lom_destroy_(T *p, long) { p->~T(); }
template <class T> inline auto lom_free_this_(T *p, int) -> decltype(T::operator delete(p), void()) { T::operator delete(p); }
template <class T> inline void lom_free_this_(T *p, long) { ::operator delete((void *)p); }
#define lom_free_this(p) lom_free_this_((p), 0)
#define lom_delete(p) lom_delete_((p), 0)
#define lom_destroy(p) lom_destroy_((p), 0)
template <class T> inline auto lom_box_new(decltype(sizeof(0)) n, int) -> decltype(T::operator new((unsigned)n)) { return T::operator new((unsigned)n); }
template <class T> inline void *lom_box_new(decltype(sizeof(0)) n, long) { return ::operator new(n); }
template <class T> inline auto lom_box_delete(void *p, int) -> decltype(T::operator delete(p), void()) { T::operator delete(p); }
template <class T> inline void lom_box_delete(void *p, long) { ::operator delete(p); }
template <class T, unsigned long N> struct lom_local_box {
    T v;
    char lom_pad_[N > sizeof(T) ? N - sizeof(T) : 1];
    template <class... A> lom_local_box(A &&...a) : v(static_cast<A &&>(a)...) {}
    static void *operator new(decltype(sizeof(0)) n) { return lom_box_new<T>(n, 0); }
    static void operator delete(void *p) { lom_box_delete<T>(p, 0); }
};
template <class T> inline auto lom_delete_arr_(T *p, unsigned fl, int) -> decltype(p->scalar_dtor_slot(0u), void()) { if (p) p->scalar_dtor_slot(fl); }
template <class T> inline void lom_delete_arr_(T *, unsigned, long) { static_assert(sizeof(T) == 0, "lom_delete_arr: the class has no scalar_dtor_slot, so the exe's virtual array delete cannot be reproduced"); }
#define lom_delete_arr(p, fl) lom_delete_arr_((p), (fl), 0)
extern "C" void *lom_vec_at(void *a, long i);
extern "C" void *lom_pl_field(void *, int) __asm__("_lom_pl_field");
extern "C" char *lom_cs_arr(void *) __asm__("_lom_cs_arr");
extern "C" int lom_cs_n(void *) __asm__("_lom_cs_n");
extern "C" void lom_g11_sub_dtor(void *) __asm__("_lom_g11_sub_dtor");
#ifdef __APPLE__
inline void *lom_vec_base(void *a) {  LOM_VIEW_prelude_85 return (char *)a - 16; }
inline int lom_vec_count(void *a) {  LOM_VIEW_prelude_86 unsigned long v; __asm__("ldur %0, [%1, #-8]" : "=r"(v) : "r"((unsigned long)a) : "memory"); return (int)v; }
inline void *lom_vec_destroy(void *a, void (*dtor)(void *))
{ LOM_VIEW_prelude_88
    unsigned long sz, cn, blk;
    __asm__("sub %0, %1, #16" : "=r"(sz) : "r"((unsigned long)a));
    __asm__("sub %0, %1, #8" : "=r"(cn) : "r"((unsigned long)a));
    blk = sz;
    unsigned long size = *(unsigned long *)sz;
    unsigned long count = *(unsigned long *)cn;
    if (count == ~0ul) dtor(a);
    while (count-- > 0) {
        void *el;
        __asm__("madd %0, %1, %2, %3" : "=r"(el) : "r"(count), "r"(size), "r"((unsigned long)a));
        dtor(el);
    }
    return (void *)blk;
}
inline int lom_vec_size(void *a) {  LOM_VIEW_prelude_103 unsigned long v; __asm__("ldur %0, [%1, #-16]" : "=r"(v) : "r"((unsigned long)a) : "memory"); return (int)v; }
#else
extern "C" unsigned long lom_vec_cookie(const void *a);
extern "C" unsigned long lom_vec_elsize(const void *a);
inline void *lom_vec_base(void *a) { return (char *)a - lom_vec_cookie(a); }
inline int lom_vec_count(void *a) { return (int)*(const volatile unsigned long *)((const char *)a - 8); }
inline int lom_vec_size(void *a) { return (int)lom_vec_elsize(a); }
inline void *lom_vec_destroy(void *a, void (*dtor)(void *))
{
    void *blk = lom_vec_base(a);
    unsigned long size = lom_vec_elsize(a);
    unsigned long count = *(const unsigned long *)((const char *)a - 8);
    if (count == ~0ul) dtor(a);
    while (count-- > 0)
        dtor((char *)a + count * size);
    return blk;
}
#endif
extern char lom_gv_5a9e04[] __asm__("_g_5a9e04");
extern char lom_gv_5aa12c[] __asm__("_g_5aa12c");
extern char lom_gv_5ae958[] __asm__("_g_5ae958");
extern char lom_gv_5ae974[] __asm__("_map_entity_table");
extern char lom_gv_5ccedc[] __asm__("_g_5ccedc");
extern char lom_gv_5cd2c4[] __asm__("_net_packet_queue");
extern char lom_gv_5cd2ec[] __asm__("_g_5cd2ec");
extern char lom_gv_5cd2f8[] __asm__("_spell_missile_type_table");
extern char lom_gv_5cd328[] __asm__("_g_5cd328");
extern char lom_gv_5cd334[] __asm__("_g_5cd334");
extern char lom_gv_5cd310[] __asm__("_g_5cd310");
extern char lom_gv_5aee6c[] __asm__("_spell_table");
extern char lom_gv_5cd304[] __asm__("_g_5cd304");
extern char lom_gv_5aef04[] __asm__("_region_map");
extern char lom_gv_5ccff4[] __asm__("_spell_request_queue");
extern char lom_gv_5cd18c[] __asm__("_g_5cd18c");
extern char lom_gv_5ccffc[] __asm__("_g_5ccffc");
extern char lom_gv_5aa258[] __asm__("_g_5aa258");
extern "C" long write(int, const void *, unsigned long);
extern "C" void abort(void);
inline void lom_native_trap(const char *msg)
{ LOM_VIEW_prelude_125
    unsigned long n = 0;
    while (msg[n])
        n++;
    write(2, "lom trap: ", 10);
    write(2, msg, n);
    write(2, "\n", 1);
    abort();
}
#endif
