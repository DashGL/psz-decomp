// FUN_02045630 - readable. matched: src/arm9/FUN_02045630.c
// Unregisters field effect slots 14..148 and deletes the effect_dat and effect_tex NARCs.

#include <psz_effect.h>

extern "C" {
extern EffectResHandles g_EffectFieldTexHandles;
extern void *g_EffectFieldTexBufs[];
extern EffectResHandles g_EffectHandlesTable[];
extern EffectBufRow g_EffectBufsTable[];
extern EffectArchiveBank g_EffectArchiveBank;

void EffectBank_UnloadField(void) {
    int i;
    int j;

    EffectRes_UnregisterSet(&g_EffectFieldTexHandles);
    for (i = 0; i < EFFECT_RES_SLOT_COUNT; i++)
        g_EffectFieldTexBufs[i] = 0;
    for (i = EFFECT_FIELD_START; i < EFFECT_TOTAL_COUNT; i++) {
        g_EffectHandlesTable[i].tex_id = EFFECT_HANDLE_NONE;
        EffectRes_UnregisterSet(&g_EffectHandlesTable[i]);
        for (j = 0; j < EFFECT_RES_SLOT_COUNT; j++)
            g_EffectBufsTable[i].ptrs[j] = 0;
    }
    if (g_EffectArchiveBank.slots[7]) {
        delete g_EffectArchiveBank.slots[7];
        g_EffectArchiveBank.slots[7] = 0;
    }
    if (g_EffectArchiveBank.slots[6]) {
        delete g_EffectArchiveBank.slots[6];
        g_EffectArchiveBank.slots[6] = 0;
    }
}
}
