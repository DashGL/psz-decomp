// FUN_0206d0b8 - readable. matched: src/arm9/FUN_0206d0b8.c
/* Initialize an AreaTransition to the unset (-1, -1) sentinel pair. */
#include <psz_field_ai.h>

void AreaTrans_Ctor(AreaTransition *trans)
{
    trans->stage_id = AREA_FIELD_INVALID;
    trans->block_id = AREA_FIELD_INVALID;
}
