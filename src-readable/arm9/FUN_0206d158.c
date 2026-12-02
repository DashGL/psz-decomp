// FUN_0206d158 - readable. matched: src/arm9/FUN_0206d158.c
/* Return 1 when an AreaTransition is in bounds and selects return block 3. */
#include <psz_field_ai.h>

int AreaTrans_IsReturn(const AreaTransition *trans)
{
    if (AreaTrans_IsInBounds(trans)) {
        if (trans->block_id == AREA_BLOCK_RETURN)
            return 1;
        return 0;
    }
    return 0;
}
