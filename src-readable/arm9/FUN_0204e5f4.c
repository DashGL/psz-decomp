// FUN_0204e5f4 - readable. matched: src/arm9/FUN_0204e5f4.c
/* Copy all four halfword fields of a battle status record and return destination. */
#include <psz_stage_v3.h>

BattleStatusRecV3 *BattleStatusRec_Copy(BattleStatusRecV3 *dst, const BattleStatusRecV3 *src)
{
    dst->status_id = src->status_id;
    dst->duration = src->duration;
    dst->power = src->power;
    dst->source_id = src->source_id;
    return dst;
}
