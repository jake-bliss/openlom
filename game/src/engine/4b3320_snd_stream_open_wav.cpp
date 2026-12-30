#include "../../include/lom/unit.h"
#include "../../include/lom/game/map/map_engine.h"
extern "C" int feof(void *);
#pragma pack(push, 1)
int G7Sb::snd_stream_open_wav(char *name)
{
    struct __attribute__((aligned(8))) L_t { char pad0[2]; char skip[2]; char tag[4]; int sz; unsigned ch; int sr; unsigned align; char dummy[4]; G7Wf wf; char lom_gap_0[4]; G7Dsd d; } L;
    if (snd_directsound == 0)
        return 0;
    if (fp != 0)
        return 0;
    fp = ((G7Rm2 *)&g_584ae8)->f4fe6e0(name);
    if (fp == 0)
        return 0;
    g7_53a140(fp, 0xc, 1);
    while (!feof(fp)) {
        if (eng_fread(L.tag, 4, 1, fp) < 1 || eng_fread(&L.sz, 4, 1, fp) < 1) {
            eng_free(fp);
            fp = 0;
            return 0;
        }
        if (strncmp(L.tag, snd_wav_fmt_chunk_tag, 3) == 0) {
            eng_fread(&name, 2, 1, fp);
            eng_fread(&L.ch, 2, 1, fp);
            eng_fread(&L.sr, 4, 1, fp);
            eng_fread(L.dummy, 4, 1, fp);
            eng_fread(L.skip, 2, 1, fp);
            eng_fread(&L.align, 2, 1, fp);
            g7_53a140(fp, L.sz - 0x10, 1);
        } else {
            if (strncmp(L.tag, snd_wav_data_chunk_tag, 4) == 0) {
                size = f548e10(f548ec0(fp));
                break;
            }
            g7_53a140(fp, L.sz, 1);
        }
    }
    *(int *)&L.wf.tag = 0;
    L.wf.ch = (short)L.ch;
    L.wf.sr = 0;
    L.wf.avg = 0;
    L.wf.tag = 1;
    *(int *)&L.wf.align = 0;
    L.wf.bits = (short)L.align;
    L.wf.align = (short)((int)((L.align & 0xffff) * (L.ch & 0xffff)) >> 3);
    L.wf.sr = L.sr;
    L.wf.avg = L.sr * (unsigned short)L.wf.align;
    L.d.size = 0;
    L.d.flags = 0;
    L.d.bytes = 0;
    L.d.bytes = bytes;
    L.d.res = 0;
    L.d.wf = 0;
    L.d.wf = &L.wf;
    L.d.size = 0x14;
    L.d.flags = 0xe0;
    L.d.res = 0;
    if (((G7Ds *)snd_directsound)->vt->create(snd_directsound, &L.d, this, 0) != 0) {
        if (fp != 0) {
            eng_free(fp);
            fp = 0;
        }
        return 0;
    }
    state = 0;
    return 1;
}
#pragma pack(pop)
