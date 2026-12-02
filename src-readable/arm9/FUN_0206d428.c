// FUN_0206d428 - readable. matched: src/arm9/FUN_0206d428.c
/* Return 1 when an AreaKey is valid and targets a non-city field area. */
#include <psz_field_ai.h>

#ifdef __cplusplus
extern "C" {
#endif

int AreaKey_IsField(const AreaKey *key)
{
    if (AreaKey_IsValid(key)) {
        s32 stage = key->stage_id;
        s32 block = key->block_id;
        int is_city = FIELD_BOOL_INT(stage == AREA_STAGE_CITY && block == AREA_BLOCK_HUB);
        int is_field = FIELD_BOOL_NOT(is_city);

        if (is_field)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
