#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/direct.h"
void __stdcall g7_4a8700(short id)
{
    char tmp[260];
    G7Ff fd;
    char b208[260];
    char b104[260];
    unsigned w;
    int z;
    if (GetTempPathA(0x104, tmp) == 0)
        tmp[0] = 0;
    f53a090(b104, "%slomd*.tmp", tmp);
    int h = f53af20(b104, &fd);
    if (h != -1) {
        f53a090(b208, "%s%s", tmp, fd.name);
        f53a790(b208);
        if (f53b050(h, &fd) == 0) {
            do {
                f53a090(b208, "%s%s", tmp, fd.name);
                f53a790(b208);
            } while (f53b050(h, &fd) == 0);
        }
    }
    G7Sf *e = (G7Sf *)g_state.find((int)id, 1);
    combat_proc_id = e->f54;
    char *name = g_5cd358.f4b9570(0x44, e->f54);
    void *fp = f539610(name, str_mode_wb);
    int i = 0;
    if (fp != 0) {
        w = 0;
        z = 0;
        if (e->f58 != 0) {
            w = 1;
            eng_fwrite(&w, 4, 1, fp);
            eng_fwrite(&z, 4, 1, fp);
            e->f58->write(fp);
        } else {
            w = 0;
            eng_fwrite(&w, 4, 1, fp);
        }
        eng_free(fp);
#ifdef __LP64__
        if (e->n4e > 0) {
            do {
                G7Sr *r = &e->a50[i];
                char *np = g_5cd358.f4b9570(0x44, r->s0);
                if (r->e8 == 0 && (r->fl4 & 1) == 0) {
                    f53a790(np);
                } else {
                    fp = f539610(np, str_mode_wb);
                    if (fp == 0)
                        return;
                    w = r->e8 != 0;
                    eng_fwrite(&w, 4, 1, fp);
                    eng_fwrite(&z, 4, 1, fp);
                    if (w != 0)
                        r->e8->write(fp);
                    eng_free(fp);
                }
                i++;
            } while (i < e->n4e);
#else
        if (e->n4e > 0) {
            int off = 0;
            do {
                char *np = g_5cd358.f4b9570(0x44, *(short *)((char *)e->a50 + off));
                lom_iptr ri = LOM_P2I(e->a50) + off;
                if (*LOM_I2P(int *, ri + 8) == 0 && (*LOM_I2P(unsigned char *, ri + 4) & 1) == 0) {
                    f53a790(np);
                } else {
                    fp = f539610(np, str_mode_wb);
                    if (fp == 0)
                        return;
                    w = *(int *)((char *)e->a50 + off + 8) != 0;
                    eng_fwrite(&w, 4, 1, fp);
                    eng_fwrite(&z, 4, 1, fp);
                    if (w != 0)
                        ((Entity *)*(int *)((char *)e->a50 + off + 8))->write(fp);
                    eng_free(fp);
                }
                i++;
                off += 0xc;
            } while (i < e->n4e);
#endif
        }
    }
}
