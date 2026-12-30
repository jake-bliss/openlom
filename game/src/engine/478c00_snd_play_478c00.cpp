#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap119.h"

#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/types/sound_manager.h"
extern void __cdecl sound_log_directsound_error(const char *ctx, int hr);
struct E1Ds {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall dup(G4CSn *src, G4CSn **out);
};
struct E1Sn : G4CSn {
};
struct E1Sn16 {
    virtual int __stdcall v0();
    virtual int __stdcall v1();
    virtual int __stdcall v2();
    virtual int __stdcall v3();
    virtual int __stdcall v4();
    virtual int __stdcall v5();
    virtual int __stdcall v6();
    virtual int __stdcall v7();
    virtual int __stdcall v8();
    virtual int __stdcall v9();
    virtual int __stdcall v10();
    virtual int __stdcall v11();
    virtual int __stdcall v12();
    virtual int __stdcall v13();
    virtual int __stdcall v14();
    virtual int __stdcall v15();
    virtual int __stdcall v16(int a);
};
int SoundManager::f478c00(int id)
{
    if (this->f13b4 == 0 || id < 0 || id > PF(this, int, 4440) - 1 || this->f13a0 <= -0x9c4)
        return -1;
    unsigned st;
    int idx;
    int *ent;
    int *ee;
    int loop;
    int i;
    G4CSn **p;
    int *e;
    for (i = 0, p = slotA, e = (int *)((char *)this + (480)); i < 5; i++, p++, e += 7) {
        G4CSn *o = *p;
        if (o) {
            int hr = o->st(&st);
            if (hr == (int)0x88780096)
                (*p)->restore();
            if (*e == f1398 && f1398 != -1 && (st & 5))
                return -1;
        }
    }
    char c = sound_find_free_channel();
    if (c == -1)
        return -1;
    idx = c;
    G4CSn **sp = (G4CSn **)((char *)this + (lom_cm(lom_offmap119_v, lom_offmap119_s, 119, 0 + lom_ix(idx * 4)) - 0));
    ent = (int *)this + idx * 7;
    ee = ent + (120);
    sound_release_slot(ee, sp);
    loop = 0;
    if (f13ac == 1)
        loop = 1;
    G4CSn **dst;
    G4CSn *src;
    E1Ds *ds;
    int hr;
    for (i = 0, e = (int *)((char *)this + (624)); i < 0x32; i++, e += 7) {
        if (*e == id) {
            ds = (E1Ds *)f13b4;
            dst = &slotB[i];
            src = *dst;
            hr = ds->dup(src, sp);
            if (hr == (int)0x88780096) {
                (*dst)->restore();
                if (sound_load_wav_buffer(id, (int *)dst) == 0)
                    return -1;
            } else if (hr != 0) {
                sound_log_directsound_error("DUPLICATE SOUND BUFFER ERROR 1", hr);
                return -1;
            }
            goto done;
        }
    }
    for (i = 0, e = (int *)((char *)this + (2024)); i < 5; i++, e += 7) {
        if (*e == id) {
            ds = (E1Ds *)f13b4;
            dst = &slotC[i];
            src = *dst;
            hr = ds->dup(src, sp);
            if (hr == (int)0x88780096) {
                (*dst)->restore();
                if (sound_load_wav_buffer(id, (int *)dst) == 0)
                    return -1;
            } else if (hr != 0) {
                sound_log_directsound_error("DUPLICATE SOUND BUFFER ERROR 2", hr);
                return -1;
            }
            goto done;
        }
    }
    i = f478a70(id);
    if (i > -1) {
        ds = (E1Ds *)f13b4;
        dst = &slotC[i];
        src = *dst;
        hr = ds->dup(src, sp);
        if (hr == (int)0x88780096) {
            (*dst)->restore();
            if (sound_load_wav_buffer(id, (int *)dst) == 0)
                return -1;
        } else if (hr != 0) {
            sound_log_directsound_error("DUPLICATE SOUND BUFFER ERROR 3", hr);
            return -1;
        }
    done:
        *ee = f1398;
        ent[(121)] = id;
        ((E1Sn16 *)*sp)->v16(0);
        (*sp)->vol(f13a0);
        (*sp)->play(0, 0, loop);
        return idx;
    }
    return -1;
}
