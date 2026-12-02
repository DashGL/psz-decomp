// FUN_0204570c - readable. matched: src/arm9/FUN_0204570c.c
// Copies the 8-byte EffectMetaEntry for effect_id (0..148) into out.

#include <psz_effect.h>

extern EffectMetaEntry g_EffectMetaTable[];

void EffectIdDB_GetMeta(EffectMetaEntry *out, int effect_id) {
    if (effect_id < EFFECT_TOTAL_COUNT) {
        out->flags = g_EffectMetaTable[effect_id].flags;
        out->param_a = g_EffectMetaTable[effect_id].param_a;
        out->param_b = g_EffectMetaTable[effect_id].param_b;
        out->param_c = g_EffectMetaTable[effect_id].param_c;
    }
}
