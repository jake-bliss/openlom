#pragma once
#include "views.h"
extern "C" void lom_refused(const char *);
long lom_cm(const int *v, const int *s, int n, long o);
int lom_cmw(const int *v, int n, long o);
template <class T, class V> inline T &lom_cst(int w, T *p, V v) { if (w == 8) *(long *)p = sizeof(V) == 8 ? (long)v : (long)(int)v; else *p = (T)v; return *p; }
template <class T> inline long lom_cld(int w, T *p) { return w == 8 ? *(long *)p : (long)*p; }
int lom_cnw(const int *v, int n, long o);
template <class T> inline T &lom_row(T *p, long o) { return *(T *)((char *)p + o); }
static inline __attribute__((always_inline)) long lom_ix(int v) { return v; }
static inline __attribute__((always_inline)) long lom_ix(long long v) { return (long)v; }
static inline __attribute__((always_inline)) long lom_ix(long v) { return v; }
static inline __attribute__((always_inline)) long lom_ix(unsigned long long v) { return (long)v; }
static inline __attribute__((always_inline)) long lom_ix(unsigned long v) { return (long)v; }
static inline __attribute__((always_inline)) long lom_ix(unsigned v) { return (int)v; }
#define LOM_UNSHIFTED(site) ({ static char lom_h; if (!lom_h) { lom_h = 1; lom_refused(site); } })
