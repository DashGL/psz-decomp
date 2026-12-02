// FUN_0206d0cc - readable. matched: src/arm9/FUN_0206d0cc.c
/* Reset an AreaTransition back to the unset (-1, -1) sentinel pair. */
#include <psz_field_ai.h>

void AreaTrans_Reset(AreaTransition *trans)
{
    trans->stage_id = AREA_FIELD_INVALID;
    trans->block_id = AREA_FIELD_INVALID;
}
