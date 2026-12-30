#include "../../include/lom/unit.h"
#include "../../include/lom/maps/offmap16146.h"

#include "../../include/lom/game/core/late_classes_bolt.h"
extern char g_55cbd0[], combat_tileset_name[];
void __stdcall f46ba20() __asm__("__Z11pool_sub_10v");
int J2Bolt::map_build_combat_map()
{
    int yy, xx, idx, k, e, cnt, n, i;
    J2Vc *old;
    if (a8 != 0) {
        g_5838a4 += -(vw * vh) * 8;
        if (a8 != 0)
            eng_dbg_free(a8, str_storm_h_path_lomse, 0x3eb, 0);
    }
    a8 = (J2Cl *)eng_dbg_alloc(vh * vw * 8, str_storm_h_path_lomse, 0x3fa, 0);
    if (a8 == 0)
        return 0;
    g_5838a4 += vh * vw * 8;
    if (ac != 0) {
        g_5838a4 += -(vh * vw) * 16;
        old = ac;
        if (old != 0) {
#ifdef __LP64__
            eng_dbg_free(lom_vec_destroy(old, (void (*)(void *))f46ba20), str_storm_h_path_lomse, 0x3f6, 0);
#else
            f539eb0(old, 16, lom_vec_count(old), f46ba20);
            if ((int *)lom_vec_base(old) != 0)
                eng_dbg_free((int *)lom_vec_base(old), str_storm_h_path_lomse, 0x3f6, 0);
#endif
        }
    }
    ac = new J2Vc[vh * vw];
    if (ac == 0)
        return 0;
    g_5838a4 += vh * vw * 16;
    for (yy = 0; yy < vh; yy++) {
        for (xx = 0; xx < vw; xx++) {
            idx = yy * vw + xx;
            k = f4a5170(vx + xx, vy + yy);
            a8[idx] = cells[k];
            int t = cells[k].t;
            J2Vc *rec;
            if (t >= 0 && t < ndefs)
                rec = &defs[t];
            else
                rec = 0;
            if (rec == 0)
                ((J2Res *)&g_584ae8)->f5047d0((const char *)g_55cbd0);
            ac[idx] = *rec;
        }
    }
    f4a4be0((const char *)combat_tileset_name);
    if (!f4a4f20(vw * 16, vh * 16, 1))
        return 0;
    f8 = 1;
    int nb[8];
    {
    int fx, fj, fy, fn, fk, fi, fcx;
    short *frs;
    int *fri;
    short *fps;
    int *fpi;
    int ib[256];
    short sb[256];
    for (fy = 0; fy < vh; fy++) {
        int base = fy * vw;
        for (fx = 0; fx < vw; fx++) {
            fi = base + fx;
            f4aafe0(&ac[fi], sb, ib);
            frs = sb;
            fri = ib;
            for (fj = 0; fj < 16; fj++) {
                fpi = fri;
                fps = frs;
                fri += 16;
                frs += 16;
                fcx = fx * 16;
                for (fn = 0; fn < 16; fn++) {
                    fk = f4a5170(fcx, fy * 16 + fj);
                    cells[fk].t = (short)td.f509570(td.tileset_self_match(*fps));
                    cells[fk].s2 = a8[fi].s2;
                    cells[fk].v = *fpi;
                    fcx++;
                    fps++;
                    fpi++;
                }
            }
        }
    }
    }
    cnt = 0;
    for (yy = 0; yy < ch; yy++) {
        for (xx = 0; xx < cw; xx++) {
            int id = td.f508f10(cells[cnt].t);
            for (e = 0; e < 8; e++) {
                int nx = g_55caf0[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622512 + lom_ix(e) * 4) - 5625364) / 4)] + xx;
                int ny;
                if (nx >= 1 && nx < cw - 1 && (ny = g_55cb10[((lom_cm(lom_offmap16146_v, lom_offmap16146_s, 16146, 5622544 + lom_ix(e) * 4) - 5625396) / 4)] + yy) >= 1 && ny < ch - 1)
                    idx = f4a5170(nx, ny);
                else
                    idx = cnt;
                nb[e] = cells[idx].t;
            }
            int *p = td.f509280(id, nb);
            if (p == 0 || *p < 1)
                p = td.tileset_self_match(id);
            cells[cnt].t = (short)td.f509570(p);
            cnt++;
        }
    }
    for (i = 0; i < nlocs; i++)
        locs[i].flags |= 0xff;
    f4aaf50(1, 1, 1);
    wrap = 0;
    int r = ((J2Sd *)&g_5876d0)->map_view_alloc_vertex_grid();
    f4a9ca0(1);
    ((J2Eg *)&region_map)->region_map_alloc(w, h);
    return r;
}
