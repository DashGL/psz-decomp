// FUN_0206d3dc - readable. matched: src/arm9/FUN_0206d3dc.c
/* Match a valid AreaKey against the eight preset demo keys and output its index. */
#include <psz_field_ai.h>

int AreaKey_GetDemoCutscene(const AreaKey *key, s32 *out_preset)
{
    AreaKey candidate;
    s32 preset_idx;

    if (AreaKey_IsValid(key)) {
        AreaKey_Ctor(&candidate);
        for (preset_idx = 0; preset_idx < AREA_DEMO_PRESET_COUNT; ++preset_idx) {
            AreaKey_BuildPreset(&candidate, preset_idx, key->stage_id, key->block_id);
            if (AreaKey_Equals(&candidate, key)) {
                if (out_preset)
                    *out_preset = preset_idx;
                return 1;
            }
        }
    }
    return 0;
}
