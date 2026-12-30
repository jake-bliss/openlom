#include "../../include/lom/unit.h"
#include "../../include/lom/lp64.h"
extern "C" char *strcpy(char *, const char *);
extern "C" int strcmp(const char *, const char *);
extern "C" int strlen(const char *);
#pragma intrinsic(strcpy, strcmp, strlen)
struct Val {
    int t;
    lom_iptr v;
};
struct Node {
    int idx;
    char *name;
    Node *l;
    Node *r;
    lom_iptr a10;
    int a14;
};
struct Lx {
    char p00[0x50];
    char lom_gap_0[80]; Val *stk;
    int cur;
    int cnt;
    char p5c[0x70 - 0x5c];
    char lom_gap_1[4]; int stop;
    Node *head;
    int nn;
    int cap;
    Node **arr;
    char p84[0x8c - 0x84];
    char lom_gap_2[4]; int cflag;
    int err;
    char lom_gap_3[4]; Val ev;
    char p9c[0xa4 - 0x9c];
    char lom_gap_6[8]; int aux;
    char lom_gap_7[4]; char pa8[0x868 - 0xa8];
    char lom_gap_8[800]; void *fp;
    char p86c[4];
    Val *pos;
    char *fname;
    int line; int  col;
    char p880[0xa68 - 0x880];
    char lom_gap_9[16]; int tabw;
    char pa6c[0xa90 - 0xa6c];
    char lom_gap_10[8]; int tot;
    void f4d4550() __asm__("__ZN4E3Gs27script_report_current_errorEv");
    void f404ab0(int c) __asm__("__ZN10GameScript11raise_errorEi");
    void f4d3930(int t, lom_iptr v) __asm__("__ZN10GameScript13exec_proc_endEj9lom_svpay");
    void f4d57c0(int t, lom_iptr v) __asm__("__ZN4D4Vm24script_vm_dispatch_tokenE11ScriptValue");
    void script_raise_error_message(char *msg) __asm__("__ZN4G9Sx26script_raise_error_messageEPc");
    Val *script_vm_make_string_literal(Val *out, char *s) __asm__("__ZN4G9Sx29script_vm_make_string_literalEP5G9ValPc");
    void script_lex_next_token(Val *out, char *s);
};
static_assert(__builtin_offsetof(Lx, err) == 248, "");
static_assert(__builtin_offsetof(Lx, ev) == 256, "");
static_assert(__builtin_offsetof(Lx, ev.v) == 264, "");
static_assert(__builtin_offsetof(Lx, p9c) == 272, "");
static_assert(__builtin_offsetof(Lx, aux) == 288, "");
static_assert(__builtin_offsetof(Lx, fp) == 3080, "");
static_assert(__builtin_offsetof(Lx, tabw) == 3624, "");
static_assert(__builtin_offsetof(Lx, tot) == 3672, "");
static_assert(sizeof(Lx) == 3680, "");
extern char str_storm_h_path_lomse[];
extern char g_579274[];
#ifdef __LP64__
extern "C" void lom_log(int, const char *, ...);
extern "C" char *getenv(const char *);
extern "C" int strncmp(const char *, const char *, unsigned long) __asm__("_lom_crt_strncmp");
__attribute__((noinline)) static void lom_lxtr(const char *nm, int id, const char *fn, int ln, int cl, unsigned long cur, unsigned long base)
{
    static int n;
    if (n >= 60 || strncmp(nm, "def", 3) != 0 || strlen(nm) < 4 || getenv("LOM_TRACE_LOC") == 0)
        return;
    n++;
    char h[200];
    char *o = h;
    static const char x[] = "0123456789abcdef";
    for (int i = -8; i < 24; i++) {
        unsigned c = *(const unsigned char *)(cur + i);
        *o++ = x[c >> 4];
        *o++ = x[c & 15];
    }
    *o = 0;
    lom_log(1, "trace_lx name=%s id=%d file=%s line=%d col=%d off=%ld bytes-8..24=%s", nm, id, fn ? fn : "-", ln, cl, (long)(cur - base), h);
}
#define LXTR(nm, id) lom_lxtr(nm, id, fname, line, col, (unsigned long)PP(0x10), (unsigned long)s)
#else
#define LXTR(nm, id)
#endif
int __cdecl f53b6e0(int c);
int __cdecl f53b6b0(int c);
int __cdecl f53b770(const char *s, const char *set);
char *__cdecl f53ae60(const char *s, int c);
int __cdecl f53ae00(const char *s, const char *fmt, ...);
int __cdecl f53a090(char *buf, const char *fmt, ...);
int __cdecl f539660(const void *b, int sz, int n, void *fp);
void *__stdcall f533864(int n, const char *file, int line, int z);
int __stdcall f53385e(void *p, const char *file, int line, int z);
#ifdef __LP64__
#define FS(o) ((((o) - 0x10) / 4) * 2)
#define FSZ 640
#define FBY(o) (((o) - 0x10) * 2)
#else
#define FS(o) (((o) - 0x10) / 4)
#define FSZ 256
#define FBY(o) ((o) - 0x10)
#endif
#define W(o) F[FS(o)]
#define WP(o) (*(lom_iptr *)&F[FS(o)])
#define PP(o) (*(char **)&F[FS(o)])
#define BY(o) (((char *)F)[FBY(o)])
#define TMPA ((Val *)&F[FS(0x40)])
#define TMPB ((Val *)&F[FS(0x48)])
#define MSG ((char *)&F[FS(0x50)])
#define FN ((char *)&F[FS(0x118)])
#define BUF2 ((char *)&F[FS(0x21c)])
#define LK (*(Node ***)&F[FS(0x20)])
#ifdef __LP64__
extern "C" void lom_names_full(int capacity);
#define NAME_ROOM() \
    do { \
        if (nn >= cap) lom_names_full(cap); \
    } while (0)
#else
#define NAME_ROOM()
#endif
#define LOOKUP(nmp, idx) \
    do { \
        LK = &head; \
        Node *nd = head; \
        for (;;) { \
            if (nd == 0) { \
                NAME_ROOM(); \
                Node *nw = (Node *)f533864((int)sizeof(Node), str_storm_h_path_lomse, 0x3ef, 0); \
                if (nw == 0) { \
                    idx = cap; \
                } else { \
                    int l2 = strlen(nmp); \
                    char *nb = (char *)f533864(l2 + 1, str_storm_h_path_lomse, 0x3fa, 0); \
                    nw->name = nb; \
                    if (nb == 0) { \
                        f53385e(nw, str_storm_h_path_lomse, 0x3eb, 0); \
                        idx = 0; \
                    } else { \
                        tot += l2 + 0x19; \
                        arr[nn] = nw; \
                        nw->l = 0; \
                        nw->r = 0; \
                        nw->idx = nn; \
                        nn++; \
                        nw->a10 = 0; \
                        nw->a14 = 0; \
                        strcpy(nb, nmp); \
                        *LK = nw; \
                        idx = nw->idx; \
                        LXTR(nmp, idx); \
                    } \
                } \
                break; \
            } \
            int r_ = strcmp(nmp, nd->name); \
            if (r_ == 0) { \
                idx = nd->idx; \
                break; \
            } \
            LK = r_ < 0 ? &nd->l : &nd->r; \
            nd = *LK; \
        } \
    } while (0)
#define POS() \
    do { \
        pos[cur].t = line; \
        pos[cur].v = col; \
    } while (0)
#define ERR3() \
    do { \
        err = 3; \
        f4d4550(); \
        err = 0; \
        aux = 0; \
    } while (0)
#define PUSHOUT(tg, vl) \
    do { \
        if (cur == 0) { \
            ERR3(); \
        } else { \
            int k_ = --cur; \
            stk[k_].t = (tg); \
            stk[k_].v = (vl); \
            POS(); \
        } \
    } while (0)
#define RET(tv, vv) \
    do { \
        out->t = (tv); \
        out->v = (vv); \
        return; \
    } while (0)
void Lx::script_lex_next_token(Val *out, char *s)
{
    int F[FSZ];
    PP(0x10) = s;
    if (cur != 0) {
        int k = --cur;
        stk[k].t = (0);
        stk[k].v = WP(0x1c);
    } else {
        ERR3();
    }
    for (int i = 0; i < 0x41; i++)
        F[FS(0x118) + i] = 0;
    W(0x3c) = cur;
    if (fname)
        strcpy(FN, fname);
    if (fp) {
        BY(0x17) = 0;
        f539660(&BY(0x17), 1, 1, fp);
        f539660(FN, 0x104, 1, fp);
    }
    line = 1;
    col = 1;
    PP(0x30) = s;
    while (!stop) {
        if (PP(0x30) != PP(0x10))
            col += PP(0x10) - PP(0x30);
        char c = *PP(0x10);
        while (c && f53b6e0(c)) {
            if (*PP(0x10) == '\n') {
                col = 1;
                line++;
            }
            if (*PP(0x10) == '\t')
                col = col + (tabw - col % tabw) + 1;
            else if (*PP(0x10) == ' ')
                col++;
            PP(0x10)++;
            c = *PP(0x10);
        }
        c = *PP(0x10);
        if (!c)
            break;
        PP(0x30) = PP(0x10);
        switch (c) {
        case '"': {
            PP(0x10)++;
            PP(0x3f4) = PP(0x10);
            W(0x3fc) = line;
            W(0x3f8) = col;
            if (*PP(0x10) != '"') {
                do {
                    PP(0x10)++;
                    if (*PP(0x10) == '\\') {
                        PP(0x10)++;
                        if (*PP(0x10) == '\n') {
                            line++;
                            col = 1;
                        }
                        if (*PP(0x10) != 0) {
                            PP(0x10)++;
                            if (*PP(0x10) == '\n') {
                                col = 1;
                                line++;
                            }
                        }
                    } else if (*PP(0x10) == '\n') {
                        col = 1;
                        line++;
                    }
                    if (*PP(0x10) == 0) {
                        if (fname == 0)
                            f53a090(MSG, "unterminated quote: line %d column %d\r\n", W(0x3fc), W(0x3f8));
                        else
                            f53a090(MSG, "unterminated quote: %s - line %d column %d\r\n", fname, W(0x3fc), W(0x3f8));
                        script_raise_error_message(MSG);
                        break;
                    }
                } while (*PP(0x10) != '"');
            }
            *PP(0x10) = 0;
#ifdef __LP64__
            Val *r = TMPA;
            script_vm_make_string_literal(r, PP(0x3f4));
#else
            Val *r = script_vm_make_string_literal(TMPA, PP(0x3f4));
#endif
            int t = r->t;
            lom_iptr v = r->v;
            WP(0x1c) = v;
            if ((char)t == 0) {
                err = 2;
                do { lom_cst(8, &(out->t),  ((t))); out->v = (v); return; } while (0);
            }
            do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((t)); stk[k_].v = (v); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
            PP(0x10)++;
            continue;
        }
        case ';':
            PP(0x10) += f53b770(PP(0x10) + 1, "\r\n") + 1;
            continue;
        case '%':
            if (cflag) {
                PP(0x10) += f53b770(PP(0x10) + 1, "\r\n") + 1;
            } else {
                col++;
                PP(0x10)++;
            }
            continue;
        case '*': {
            char *nm = fname;
            if (nm == 0)
                nm = g_579274;
            f53a090(BUF2, "%s line %d column %d", nm, line, col);
#ifdef __LP64__
            Val *r = TMPB;
            script_vm_make_string_literal(r, BUF2);
#else
            Val *r = script_vm_make_string_literal(TMPB, BUF2);
#endif
            int t = r->t;
            lom_iptr v = r->v;
            WP(0x1c) = v;
            if ((char)t == 0) {
                err = 2;
                do { lom_cst(8, &(out->t),  ((t))); out->v = (v); return; } while (0);
            }
            do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((t)); stk[k_].v = (v); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
            PP(0x10)++;
            continue;
        }
        case '[':
            do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((0xa)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
            PP(0x10)++;
            continue;
        case ']':
            do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((0xb)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
            PP(0x10)++;
            continue;
        case '{':
            do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((0xc)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
            PP(0x10)++;
            continue;
        case '}': {
            int t;
            lom_iptr v;
            v = WP(0x1c);
            ev.t = 0xd;
            ev.v = v;
            f4d3930(0xd, v);
            if (err != 0 && aux == 0)
                f4d4550();
            if (cur < cnt) {
                int k = cur++;
                t = lom_cld(8, &(stk[k].t));
                v = stk[k].v;
            } else {
                err = 6;
                f4d4550();
                v = W(0x44);
                err = 0;
                aux = 0;
                t = 0;
            }
            W(0x18) = t;
            WP(0x1c) = v;
            do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((t)); stk[k_].v = (v); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
            PP(0x10)++;
            continue;
        }
        default: {
            char *w;
#define w PP(0x10)
            int len = f53b770(w, "[]{}\"\r\n\t;% ");
            W(0x2c) = len;
            if (len == 0) {
                PP(0x10) = w + 1;
                continue;
            }
            char *e = w + len;
            BY(0x17) = *e;
            *e = 0;
            PP(0x38) = e;
            W(0x24) = len;
            int idx;
            if (f53ae60(w, '.')) {
                if (f53ae00(w, "%f%n", &W(0x34), &W(0x24)) <= 0) {
                    err = 9;
                    do { lom_cst(8, &(out->t),  ((0))); out->v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); return; } while (0);
                }
                WP(0x1c) = W(0x34);
                do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((4)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
            } else {
                char c0 = *w;
                if (c0 == '+' || c0 == '-' || f53b6b0(c0)) {
                    if (f53ae00(w, "%d%n", &W(0x2c), &W(0x24)) <= 0) {
                        err = 9;
                        do { lom_cst(8, &(out->t),  ((0))); out->v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); return; } while (0);
                    }
                    WP(0x1c) = W(0x2c);
                    do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((1)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
                } else if (strcmp(w, "<<") == 0) {
                    do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((0xe)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
                } else if (strcmp(w, ">>") == 0) {
                    do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((0xf)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
                } else if (*w == '/') {
                    PP(0x28) = w + 1;
                    LOOKUP(PP(0x28), idx);
                    if ((unsigned)idx >= (unsigned)cap) {
                        err = 0xa;
                        do { lom_cst(8, &(out->t),  ((0))); out->v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); return; } while (0);
                    }
                    WP(0x1c) = idx;
                    do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((0x105)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
                } else {
                    LOOKUP(w, idx);
                    WP(0x1c) = idx;
                    if (cur == 0) {
                        f404ab0(3);
                    } else {
                        do { if (cur == 0) { do { err = 3; f4d4550(); err = 0; aux = 0; } while (0); } else { int k_ = --cur; stk[k_].t = ((5)); stk[k_].v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); do { lom_cst(8, &(pos[cur].t),  (line)); pos[cur].v = col; } while (0); } } while (0);
                    }
                }
            }
#undef w
            *PP(0x38) = BY(0x17);
            if (W(0x24) > 0)
                PP(0x10) = PP(0x10) + W(0x24);
            else
                PP(0x10) = PP(0x10) + 1;
            continue;
        }
        }
    }
    if (stop)
        do { lom_cst(8, &(out->t),  ((0))); out->v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); return; } while (0);
    Val *ptr = &stk[W(0x3c)];
    if ((char)ptr->t != 0) {
        err = 6;
        do { lom_cst(8, &(out->t),  ((0))); out->v = ((*(lom_iptr *)&F[((((0x1c) - 0x10) / 4) * 2)])); return; } while (0);
    }
    lom_cst(8, &(ptr->t),  (0xc));
    f4d57c0(0xd, WP(0x1c));
    lom_cst(8, &(out->t),  (lom_cld(8, &(stk[cur].t))));
    out->v = stk[cur].v;
}
