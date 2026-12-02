// FUN_0206d0c4 - readable. matched: src/arm9/FUN_0206d0c4.c
/* Assign the stage and block identifiers of an AreaTransition. */
#include <psz_field_ai.h>

void AreaTrans_Set(AreaTransition *trans, u32 stage_id, u32 block_id)
{
    trans->stage_id = stage_id;
    trans->block_id = block_id;
}
