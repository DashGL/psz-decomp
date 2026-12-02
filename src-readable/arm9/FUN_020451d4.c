// FUN_020451d4 - readable. matched: src/arm9/FUN_020451d4.c
// Loads item/global_tex.narc and item/global_dat.narc and registers effect slots 0..10.

#include <psz_effect.h>

extern char g_GlobalTexMountName[];
extern char g_GlobalTexNarcPath[];
extern char g_GlobalDatMountName[];
extern char g_GlobalDatNarcPath[];
extern EffectTexBufBlock g_EffectTexBufBlock;
extern EffectResHandles g_EffectGlobalTexHandles;
extern void *g_EffectGlobalTexBufs[];
extern EffectArchiveBank g_EffectArchiveBank;
extern EffectIndexRow g_EffectIndexTable[];
extern EffectBufRow g_EffectBufsTable[];
extern EffectResHandles g_EffectHandlesTable[];
extern EffectTexHandleTable g_EffectTexHandleTable;

void EffectBank_LoadGlobal(void) {
    NARCArchive *tex_arc = psz_new(sizeof(*tex_arc));
    NARCArchive *dat_arc;
    EffectIndexRow row;
    int i;
    int slot;

    if (tex_arc)
        tex_arc = NARC_Ctor(tex_arc, g_GlobalTexMountName, 0);
    if (tex_arc && NARC_LoadSync(tex_arc, g_GlobalTexNarcPath, 0)) {
        g_EffectTexBufBlock.global_tex_buf = NARC_GetFileByIndex(tex_arc, 0);
        EffectRes_RegisterSet(&g_EffectGlobalTexHandles, g_EffectGlobalTexBufs, 0);
    }
    dat_arc = psz_new(sizeof(*dat_arc));
    if (dat_arc)
        dat_arc = NARC_Ctor(dat_arc, g_GlobalDatMountName, 0);
    g_EffectArchiveBank.slots[1] = dat_arc;
    if (dat_arc && NARC_LoadSync(dat_arc, g_GlobalDatNarcPath, 0)) {
        for (i = EFFECT_GLOBAL_START; i < EFFECT_GLOBAL_END; i++) {
            void **ptrs;
            row = g_EffectIndexTable[i];
            ptrs = g_EffectBufsTable[i].ptrs;
            for (slot = 0; slot < EFFECT_RES_SLOT_COUNT; slot++) {
                if (slot != 1 && row.indices[slot] >= 0) {
                    void *entry = NARC_GetFileByIndex(g_EffectArchiveBank.slots[1], row.indices[slot]);
                    if (slot < EFFECT_RES_SLOT_COUNT)
                        ptrs[slot] = entry;
                }
            }
            EffectRes_RegisterSet(&g_EffectHandlesTable[i], ptrs, 0);
            if (row.indices[1] >= 0)
                EffectRes_BindSharedTex(&g_EffectHandlesTable[i], g_EffectTexHandleTable.global_tex_id);
        }
    }
    g_EffectArchiveBank.slots[4] = tex_arc;
}
