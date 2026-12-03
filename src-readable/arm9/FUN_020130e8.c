// FUN_020130e8 - readable. matched: src/arm9/FUN_020130e8.c
/* Transfer an NNS_G2d OAM manager's shadow OAM and affine entries to Main or Sub engine OAM hardware. */
#include "psz_arm_tail_v1.h"
#pragma opt_dead_assignments off

static inline void At1_G2dLoadOamRange(At1G2dOamManager *mgr)
{
    At1G2dOamEntry *entry = &g_G2dOamBufferTables[mgr->engine_type].entries[mgr->attr_area.from_idx];
    u16 count = AT1_U16(mgr->attr_area.to_idx - mgr->attr_area.from_idx + 1);
    u16 offset = AT1_U16(mgr->attr_area.from_idx * 8);
    u16 idx;
    void (*upload)(const void *, u32, u32) = g_G2dOamUploadFuncs[mgr->engine_type];

    for (idx = 0; idx < count; idx++) {
        upload(entry, offset, 6);
        offset += 8;
        entry++;
    }
}

static inline void At1_G2dLoadAffineRange(At1G2dOamManager *mgr)
{
    At1G2dOamAffineEntry *aff = AT1_G2D_OAM_AFFINE_PTR(mgr);
    u16 count = AT1_U16(mgr->affine_area.to_idx - mgr->affine_area.from_idx + 1);
    u16 offset = AT1_U16(mgr->affine_area.from_idx * 32);
    u16 idx;
    void (*upload)(const void *, u32, u32) = g_G2dOamUploadFuncs[mgr->engine_type];

    for (idx = 0; idx < count; idx++) {
        upload(&aff->pa, offset + 6, 2);
        upload(&aff->pb, offset + 14, 2);
        upload(&aff->pc, offset + 22, 2);
        upload(&aff->pd, offset + 30, 2);
        offset += 32;
        aff++;
    }
}

static inline void At1_G2dApplyFastOam(At1G2dOamManager *mgr)
{
    int engine = mgr->engine_type;
    u16 start = mgr->attr_area.from_idx;
    At1G2dOamEntry *base = g_G2dOamBufferTables[engine].entries;
    u16 offset = AT1_U16(start * 8);
    u16 byte_size = AT1_U16((mgr->attr_area.to_idx - start + 1) * 8);

    AT1_DC_FLUSH_U32(&base[start], byte_size);
    switch (engine) {
    case 0:
        GX_LoadOAM(&base[start], offset, byte_size);
        break;
    case 1:
        GXS_LoadOAM(&base[start], offset, byte_size);
        break;
    }
}

void NNS_G2dApplyOamManagerToHW(At1G2dOamManager *mgr)
{
    if (mgr->fast_apply)
        At1_G2dApplyFastOam(mgr);
    else {
        At1_G2dLoadOamRange(mgr);
        if (At1_G2dIsManageAreaValid(&mgr->affine_area))
            At1_G2dLoadAffineRange(mgr);
    }
}
