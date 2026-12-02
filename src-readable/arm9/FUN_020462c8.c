// FUN_020462c8 - readable. matched: src/arm9/FUN_020462c8.c
// Returns the default weapon offset VecFx32 stored in the global EffectArchiveBank.

#include <psz_effect.h>

extern EffectArchiveBank g_EffectArchiveBank;

void WeaponIdDB_GetDefaultOffset(VecFx32 *out) {
    VecFx32 temp;
    vec3_set(&temp, g_EffectArchiveBank.default_offset.x, g_EffectArchiveBank.default_offset.y, g_EffectArchiveBank.default_offset.z);
    *out = temp;
}
