// FUN_0206d1a8 - readable. matched: src/arm9/FUN_0206d1a8.c
/* Return 1 when lhs is a valid AreaKey and all five fields match rhs. */
#include <psz_field_ai.h>

int AreaKey_Equals(const AreaKey *lhs, const AreaKey *rhs)
{
    if (!AreaKey_IsValid(lhs))
        return 0;
    if (rhs->room_id == lhs->room_id && rhs->sub_id == lhs->sub_id &&
        rhs->variant_id == lhs->variant_id && rhs->block_id == lhs->block_id &&
        rhs->stage_id == lhs->stage_id)
        return 1;
    return 0;
}
