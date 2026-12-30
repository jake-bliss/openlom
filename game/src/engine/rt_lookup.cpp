#include "../../include/lom/unit.h"
long lom_cm(const int *v, const int *s, int n, long o) { int a = 0; while (n > 1) { int h = n / 2; if (v[a + h] <= o) { a += h; n -= h; } else n = h; } return o + s[a]; }
int lom_cmw(const int *v, int n, long o) { int a = 0; if (n <= 0) return 4; while (n > 1) { int h = n / 2; if (v[a + h] <= o) { a += h; n -= h; } else n = h; } return v[a] == o ? 8 : 4; }
int lom_cnw(const int *v, int n, long o) { int a = 0; if (n <= 0) return 4; while (n > 1) { int h = n / 2; if (v[a + h] <= o) { a += h; n -= h; } else n = h; } return v[a] == o ? 8 : 4; }
