// FUN_020452ec - readable. matched: src/arm9/FUN_020452ec.c
// Unregisters effect slots 0..10 and deletes the global_dat and global_tex NARCs.

#include <psz_effect.h>

extern "C" {
extern EffectResHandles g_EffectGlobalTexHandles;
extern void *g_EffectGlobalTexBufs[];
extern EffectResHandles g_EffectHandlesTable[];
extern EffectBufRow g_EffectBufsTable[];
extern EffectArchiveBank g_EffectArchiveBank;

void EffectBank_UnloadGlobal(void) {
    int i;
    int j;

    EffectRes_UnregisterSet(&g_EffectGlobalTexHandles);
    for (i = 0; i < EFFECT_RES_SLOT_COUNT; i++)
        g_EffectGlobalTexBufs[i] = 0;
    for (i = EFFECT_GLOBAL_START; i < EFFECT_GLOBAL_END; i++) {
        g_EffectHandlesTable[i].tex_id = EFFECT_HANDLE_NONE;
        EffectRes_UnregisterSet(&g_EffectHandlesTable[i]);
        for (j = 0; j < EFFECT_RES_SLOT_COUNT; j++)
            g_EffectBufsTable[i].ptrs[j] = 0;
    }
    if (g_EffectArchiveBank.slots[1]) {
        delete g_EffectArchiveBank.slots[1];
        g_EffectArchiveBank.slots[1] = 0;
    }
    if (g_EffectArchiveBank.slots[4]) {
        delete g_EffectArchiveBank.slots[4];
        g_EffectArchiveBank.slots[4] = 0;
    }
}
}
