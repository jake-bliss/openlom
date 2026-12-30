#include "../../include/lom/unit.h"
#include "../../include/lom/game/core/engine.h"
struct Vt {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void save(void *fp);
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual int get();
};
#ifdef __LP64__
#define Spr SprN
struct Spr : Vt {
    int kind;
    char p0c[56 - 12];
    int loc;
    char p3c[136 - 60];
    Vt *o11;
    Vt *o12;
    char p98[176 - 152];
    Vt *o16;
};
#else
struct Spr : Vt {
    int kind;
    char p08[0x1c - 8];
    int loc;
    char p20[0x44 - 0x20];
    Vt *o11;
    Vt *o12;
    char p4c[0x58 - 0x4c];
    Vt *o16;
};
#endif
extern int combat_attacker_army_id;
extern int combat_defender_army_id;
extern int g_5aad84;
struct Holder { Vt *vt; };
extern Holder combat_defender_army;
extern Map g_5ae958;
int __cdecl h53ac20(void *);
int __cdecl h53a140(void *, int, int);
struct Self {
    char p00[8];
    char lom_gap_0[8]; Spr **items;
    char p0c[4];
    char lom_gap_1[4]; int count;
    char lom_gap_2[4]; char p14[0x24 - 0x14];
    char lom_gap_3[16]; int first;
    int sprites_save_map_part(void *fp);
};
int Self::sprites_save_map_part(void *fp)
{
    int n = 0;
    int pos, end, i, rec;
    if (fp == 0)
        return 0;
    pos = h53ac20(fp);
    eng_fwrite(&n, 4, 1, fp);
    for (i = lom_cld(8, &(first)); i < count; i++) {
        Spr *s = items[i];
        if (s == 0)
            continue;
        int kind = s->kind;
        int viaLoc = 0;
        if (kind == 0) {
            if (combat_attacker_army_id == i || combat_defender_army_id == i)
                viaLoc = 1;
        } else if (kind == 1) {
            if (combat_attacker_army_id == i || combat_defender_army_id == i) {
                if (s->o16 == 0)
                    viaLoc = 1;
                else {
                    rec = 0;
                    eng_fwrite(&rec, 4, 1, fp);
                    s->o16->save(fp);
                    n++;
                }
            }
        } else if (kind == 2) {
            if (combat_attacker_army_id == i || combat_defender_army_id == i) {
                if (s->o12 == 0)
                    viaLoc = 1;
                else {
                    rec = 0;
                    eng_fwrite(&rec, 4, 1, fp);
                    s->o12->save(fp);
                    n++;
                }
            }
        } else if (kind == 3) {
            if (s->loc == g_5aad84) {
                int ga = ((Vt *)(void *)&combat_defender_army)->get();
                int gb = s->get();
                if (ga == gb && s->o11 != 0) {
                    rec = 0;
                    eng_fwrite(&rec, 4, 1, fp);
                    s->o11->save(fp);
                    n++;
                }
            }
        } else
            viaLoc = 1;
        if (viaLoc) {
            if (g_5ae958.map_in_view(s->loc) != 0) {
                rec = items[i]->kind;
                eng_fwrite(&rec, 4, 1, fp);
                items[i]->save(fp);
                n++;
            }
        }
    }
    end = h53ac20(fp);
    h53a140(fp, pos, 0);
    eng_fwrite(&n, 4, 1, fp);
    h53a140(fp, end, 0);
    return 1;
}
