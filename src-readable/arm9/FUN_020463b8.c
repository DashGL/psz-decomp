// FUN_020463b8 - readable. matched: src/arm9/FUN_020463b8.c
// Returns an 8-byte EffectClassEntry from g_EffectClassTable (or alternate set g_EffectClassTableAlt).

#include <psz_effect.h>

extern EffectClassEntry g_EffectClassTable[][6];
extern EffectClassEntry g_EffectClassTableAlt[][6];

EffectClassEntry EffectIdDB_GetClassEntry(int alt_set, u32 a, u32 b, u32 c) {
    EffectClassEntry value = g_EffectClassTable[a][b * 2 + c];
    if (alt_set == 1) {
        value.param_a = g_EffectClassTableAlt[a][b * 2 + c].param_a;
        value.param_b = g_EffectClassTableAlt[a][b * 2 + c].param_b;
        value.param_c = g_EffectClassTableAlt[a][b * 2 + c].param_c;
        value.flags = g_EffectClassTableAlt[a][b * 2 + c].flags;
    }
    return value;
}
