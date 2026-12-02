// FUN_020456bc - readable. matched: src/arm9/FUN_020456bc.c
// Copies the 14-byte EffectResHandles for an effect ID and attaches the global (<11) or field (>=11) texture ID.

#include <psz_effect.h>

extern const EffectResHandles g_EffectHandlesTable[];
extern const EffectTexHandleTable g_EffectTexHandleTable;
extern const EffectArchiveBank g_EffectArchiveBank;

void EffectBank_GetHandles(EffectResHandles *out, int effect_id) {
    out->mdl_id = g_EffectHandlesTable[effect_id].mdl_id;
    out->tex_id = g_EffectHandlesTable[effect_id].tex_id;
    out->anims = g_EffectHandlesTable[effect_id].anims;
    if (effect_id < EFFECT_GLOBAL_END)
        out->tex_id = g_EffectTexHandleTable.global_tex_id;
    else
        out->tex_id = g_EffectArchiveBank.field_tex_id;
}
