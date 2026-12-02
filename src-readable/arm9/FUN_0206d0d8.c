// FUN_0206d0d8 - readable. matched: src/arm9/FUN_0206d0d8.c
/* Return 1 when an AreaTransition stage is in [0, 8] and block is in [0, 11]. */
#include <psz_field_ai.h>

int AreaTrans_IsInBounds(const AreaTransition *trans)
{
    if (trans->stage_id < 0 || trans->stage_id >= AREA_STAGE_COUNT)
        return 0;
    if (trans->block_id < 0 || trans->block_id >= AREA_BLOCK_COUNT)
        return 0;
    return 1;
}
