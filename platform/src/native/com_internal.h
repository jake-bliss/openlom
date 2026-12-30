#ifndef LOM_COM_INTERNAL_H
#define LOM_COM_INTERNAL_H

#include <stdint.h>
#include "lom_platform.h"

#define INC(p) __atomic_add_fetch((p), 1, __ATOMIC_SEQ_CST)
#define DEC(p) __atomic_sub_fetch((p), 1, __ATOMIC_SEQ_CST)
#define V(x) ((const void *)(x))

enum {
    DD_OK = 0,
    E_FAIL_ = (int32_t)0x80004005, E_NOINTERFACE_ = (int32_t)0x80004002, E_NOTIMPL_ = (int32_t)0x80004001, E_POINTER_ = (int32_t)0x80004003,
    E_INVALIDARG_ = (int32_t)0x80070057, E_OUTOFMEMORY_ = (int32_t)0x8007000e, CLASS_E_NOAGGREGATION_ = (int32_t)0x80040110,
    DDERR_INVALIDMODE = (int32_t)0x88760078, DDERR_INVALIDRECT = (int32_t)0x88760096, DDERR_NOCOLORKEYHW = (int32_t)0x887600dc,
    DDERR_SURFACEBUSY = (int32_t)0x887601ae, DDERR_NOPALETTEATTACHED = (int32_t)0x8876023c, DDERR_NOTFLIPPABLE = (int32_t)0x88760246,
    DDERR_NOTLOCKED = (int32_t)0x88760248,
    DSERR_CONTROLUNAVAIL = (int32_t)0x8878001e, DSERR_INVALIDCALL = (int32_t)0x88780032, DSERR_PRIOLEVELNEEDED = (int32_t)0x88780046,
    DSERR_NODRIVER = (int32_t)0x88780078, DSERR_ALREADYINITIALIZED = (int32_t)0x88780082
};

extern lom_surface *lom_com_frame;
extern int32_t lom_com_dirty;
extern uint32_t lom_com_last_present;
void lom_com_present_trace(const char *site);
void lom_com_dump_written(void);

#endif
