#include "../../include/lom/unit.h"
#include "../../include/lom/game/interface/ui_sound.h"
#include "../../include/lom/lp64.h"
#include "../../include/lom/clip_view.h"
struct E1Cr {
    void dirty_region_remove_at(int i) __asm__("__ZN5G4CRl22dirty_region_remove_atEi");
};
int G4CClip::dirty_region_merge_rect(G4CRc r)
{
    volatile int room[4];
    room[0] = 0;
    int param_1 = r.l, param_2 = r.t, param_3 = r.r, param_4 = r.b;
    int iVar5 = param_3;
    LOM_IWSELF(V476270, self, this);
    int iVar1, iVar2, iVar4, iVar7, iVar8, local_24, local_28;
    int *piVar6;
    LOM_IPSH_DECL(iVar4) LOM_IPSH_DECL(iVar5) LOM_IPSH_DECL(iVar7)
    int bVar3;
    G4CRc q;
LAB_0047627d:
    for (;;) {
        local_24 = 0;
        local_28 = 0;
        for (;;) {
            if (lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((0) * 4), (4)) <= local_28) {
                if (lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((0) * 4), (4)) < lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((1) * 4), (4))) {
                    piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((0) * 4), (4)) * 0x10);
                    piVar6[0] = param_1;
                    piVar6[1] = param_2;
                    piVar6[2] = iVar5;
                    piVar6[3] = param_4;
                    lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((0) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((0) * 4), (4)) + 1;
                    lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) + ((iVar5 - param_1) + 1) * ((param_4 - param_2) + 1);
                    return 1;
                }
                lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((3) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((3) * 4), (4)) + 1;
                return 0;
            }
            piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_24);
            iVar7 = *(int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_24);
            if (iVar7 == param_1 && (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:40: []: object of unknown layout"), piVar6[2]) == iVar5 && ((LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:40: []: object of unknown layout"), piVar6[1]) == param_4 + 1 || (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:40: []: object of unknown layout"), piVar6[3]) == param_2 - 1)) {
                ((iVar4_ip) = (lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10));
                iVar7 = *(int *)(LOM_IPSH(iVar4) + 4);
                if (iVar7 < param_2)
                    param_2 = iVar7;
                iVar7 = *(int *)(LOM_IPSH(iVar4) + 0xc);
                if (iVar7 < param_4)
                    goto LAB_004763f3;
                ((E1Cr *)this)->dirty_region_remove_at(local_28);
                param_4 = iVar7;
                goto LAB_0047627d;
            }
            iVar4 = (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:52: []: object of unknown layout"), piVar6[1]);
            if (iVar4 == param_2 && (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:53: []: object of unknown layout"), piVar6[3]) == param_4 && (iVar7 == iVar5 + 1 || (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:53: []: object of unknown layout"), piVar6[2]) == param_1 - 1))
                break;
            if (iVar7 <= iVar5 && (iVar1 = (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:55: []: object of unknown layout"), piVar6[2]), param_1 <= iVar1) && iVar4 <= param_4 && (iVar2 = (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:55: []: object of unknown layout"), piVar6[3]), iVar5 = param_3, param_2 <= iVar2)) {
                if (param_1 < iVar7) {
                LAB_00476342:
                    if (param_3 < iVar1 || iVar4 < param_2 || param_4 < iVar2) {
                        if (iVar7 != param_1 || iVar1 != param_3)
                            goto LAB_004767f8;
                        ((iVar4_ip) = (local_28 * 0x10 + lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8))));
                        iVar7 = *(int *)(LOM_IPSH(iVar4) + 4);
                        if (iVar7 < param_2)
                            param_2 = iVar7;
                        iVar7 = *(int *)(LOM_IPSH(iVar4) + 0xc);
                        if (iVar7 < param_4)
                            goto LAB_0047646a;
                        ((E1Cr *)this)->dirty_region_remove_at(local_28);
                        param_4 = iVar7;
                        goto LAB_0047627d;
                    }
                    ((E1Cr *)this)->dirty_region_remove_at(local_28);
                    local_28 = local_28 - 1;
                    local_24 = local_24 - 0x10;
                } else {
                    if (param_3 <= iVar1 && iVar4 <= param_2 && param_4 <= iVar2)
                        return 1;
                    if (param_1 <= iVar7)
                        goto LAB_00476342;
                LAB_004767f8:
                    if (iVar4 == param_2 && iVar2 == param_4) {
                        piVar6 = (int *)(local_28 * 0x10 + lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)));
                        iVar5 = *piVar6;
                        if (iVar5 < param_1)
                            param_1 = iVar5;
                        iVar5 = piVar6[2];
                        if (param_3 <= iVar5)
                            param_3 = iVar5;
                    LAB_0047646a:
                        ((E1Cr *)this)->dirty_region_remove_at(local_28);
                        iVar5 = param_3;
                        goto LAB_0047627d;
                    }
                    if (param_1 < iVar7 || iVar1 < param_3) {
                        if (param_2 < iVar4) {
                        LAB_004768ba:
                            if (param_4 < iVar2) {
                                iVar8 = param_2;
                                if (iVar7 < param_1) {
                                    ((iVar7_ip) = (lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10));
                                    iVar5 = *(int *)(LOM_IPSH(iVar7) + 4);
                                    q.l = *(int *)(LOM_IPSH(iVar7) + 8) + 1; q.t = iVar5; q.r = param_3; q.b = param_4;
                                    bVar3 = dirty_region_merge_rect(q);
                                    param_4 = iVar5 - 1;
                                    if (bVar3 == 0)
                                        return bVar3;
                                LAB_0047676a:
                                    q.l = param_1; q.t = iVar8; q.r = param_3; q.b = param_4;
                                    bVar3 = dirty_region_merge_rect(q);
                                    return bVar3 != 0;
                                }
                                if (param_3 < iVar1) {
                                    piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10);
                                    iVar5 = piVar6[1];
                                    q.l = param_1; q.t = iVar5; q.r = *piVar6 - 1; q.b = param_4;
                                    bVar3 = dirty_region_merge_rect(q);
                                    param_4 = iVar5 - 1;
                                    if (bVar3 == 0)
                                        return bVar3;
                                    goto LAB_0047676a;
                                }
                                lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) - ((iVar1 - iVar7) + 1) * ((iVar2 - iVar4) + 1);
                                (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:123: []: object of unknown layout"), piVar6[1]) = param_4 + 1;
                            } else {
                                if (iVar7 < param_1) {
                                    lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) - ((iVar1 - iVar7) + 1) * ((iVar2 - iVar4) + 1);
                                    (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:127: []: object of unknown layout"), piVar6[2]) = param_1 - 1;
                                    piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_24);
                                    lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) + (((LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:129: []: object of unknown layout"), piVar6[3]) - (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:129: []: object of unknown layout"), piVar6[1])) + 1) * (((LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:129: []: object of unknown layout"), piVar6[2]) - *piVar6) + 1);
                                    goto LAB_00476380;
                                }
                                lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) - ((iVar1 - iVar7) + 1) * ((iVar2 - iVar4) + 1);
                                *piVar6 = param_3 + 1;
                            }
                        } else {
                            if (param_4 <= iVar2) {
                                if (param_1 < iVar7 && iVar1 < param_3) {
                                    piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10);
                                    iVar5 = piVar6[2];
                                    q.l = param_1; q.t = param_2; q.r = *piVar6 - 1; q.b = param_4;
                                    bVar3 = dirty_region_merge_rect(q);
                                    if (bVar3 == 0)
                                        return bVar3;
                                    q.l = iVar5 + 1; q.t = param_2; q.r = param_3; q.b = param_4;
                                    bVar3 = dirty_region_merge_rect(q);
                                    return bVar3 != 0;
                                }
                                if (param_1 < iVar7) {
                                    param_3 = iVar7 - 1;
                                    iVar5 = param_3;
                                } else {
                                    param_1 = iVar1 + 1;
                                }
                                goto LAB_00476380;
                            }
                            if (param_2 <= iVar4)
                                goto LAB_004768ba;
                            if (iVar7 < param_1) {
                                ((iVar7_ip) = (lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10));
                                iVar5 = *(int *)(LOM_IPSH(iVar7) + 0xc);
                                iVar8 = iVar5 + 1;
                                q.l = *(int *)(LOM_IPSH(iVar7) + 8) + 1; q.t = param_2; q.r = param_3; q.b = iVar5;
                                bVar3 = dirty_region_merge_rect(q);
                                if (bVar3 == 0)
                                    return bVar3;
                                goto LAB_0047676a;
                            }
                            if (param_3 < iVar1) {
                                piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10);
                                iVar5 = piVar6[3];
                                iVar8 = iVar5 + 1;
                                q.l = param_1; q.t = param_2; q.r = *piVar6 - 1; q.b = iVar5;
                                bVar3 = dirty_region_merge_rect(q);
                                if (bVar3 == 0)
                                    return bVar3;
                                goto LAB_0047676a;
                            }
                            lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) - ((iVar1 - iVar7) + 1) * ((iVar2 - iVar4) + 1);
                            (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:179: []: object of unknown layout"), piVar6[3]) = param_2 - 1;
                        }
                        piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_24);
                        lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) = lom_cwat<(4)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((2) * 4), (4)) + (((LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:182: []: object of unknown layout"), piVar6[3]) - (LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:182: []: object of unknown layout"), piVar6[1])) + 1) * (((LOM_UNSHIFTED("src/eng/476270_dirty_region_merge_rect.cpp:182: []: object of unknown layout"), piVar6[2]) - *piVar6) + 1);
                    } else {
                        if (param_2 < iVar4) {
                            if (iVar2 < param_4) {
                                ((iVar5_ip) = (lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10));
                                iVar8 = *(int *)(LOM_IPSH(iVar5) + 0xc) + 1;
                                q.l = param_1; q.t = param_2; q.r = param_3; q.b = *(int *)(LOM_IPSH(iVar5) + 4) - 1;
                                bVar3 = dirty_region_merge_rect(q);
                                if (bVar3 == 0)
                                    return bVar3;
                                goto LAB_0047676a;
                            }
                            if (param_2 < iVar4) {
                                param_4 = iVar4 - 1;
                                goto LAB_00476380;
                            }
                        }
                        param_2 = iVar2 + 1;
                    }
                }
            }
        LAB_00476380:
            local_28 = local_28 + 1;
            local_24 = local_24 + 0x10;
        }
        piVar6 = (int *)(lom_cwat<(8)>((char *)lom_civ(self) + lom_cvoff<lom_cview<decltype(self)>::t>((4) * 4), (8)) + local_28 * 0x10);
        iVar7 = *piVar6;
        if (iVar7 < param_1)
            param_1 = iVar7;
        iVar7 = piVar6[2];
        if (iVar5 <= iVar7) {
            iVar5 = iVar7;
            param_3 = iVar7;
        }
    LAB_004763f3:
        ((E1Cr *)this)->dirty_region_remove_at(local_28);
    }
}
