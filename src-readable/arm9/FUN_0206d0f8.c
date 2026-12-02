// FUN_0206d0f8 - readable. matched: src/arm9/FUN_0206d0f8.c
/* Return 1 when an AreaTransition is valid and points to the city hub (0, 1). */
#include <psz_field_ai.h>

#ifdef __cplusplus
extern "C" {
#endif

int AreaKey_IsEmpty(const AreaTransition *trans)
{
    if (AreaTrans_IsInBounds(trans)) {
        s32 stage = trans->stage_id;
        s32 block = trans->block_id;
        int is_city = FIELD_BOOL_INT(stage == AREA_STAGE_CITY && block == AREA_BLOCK_HUB);

        if (is_city)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
