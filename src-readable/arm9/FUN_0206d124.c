// FUN_0206d124 - readable. matched: src/arm9/FUN_0206d124.c
/* Return 1 when an AreaTransition is valid and targets a non-city field area. */
#include <psz_field_ai.h>

#ifdef __cplusplus
extern "C" {
#endif

int AreaTrans_IsValid(const AreaTransition *trans)
{
    if (AreaTrans_IsInBounds(trans)) {
        s32 stage = trans->stage_id;
        s32 block = trans->block_id;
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
