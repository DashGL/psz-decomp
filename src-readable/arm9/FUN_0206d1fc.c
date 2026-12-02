// FUN_0206d1fc - readable. matched: src/arm9/FUN_0206d1fc.c
/* Validate all five AreaKey fields against their respective stage/block/room limits. */
#include <psz_field_ai.h>

int AreaKey_IsValid(const AreaKey *key)
{
    if (key->room_id < 0 || key->room_id >= AREA_ROOM_COUNT)
        return 0;
    if (key->stage_id < 0 || key->stage_id >= AREA_STAGE_COUNT)
        return 0;
    if (key->block_id < 0 || key->block_id >= AREA_BLOCK_COUNT)
        return 0;
    if (key->variant_id < 0 || key->variant_id >= AREA_VARIANT_COUNT)
        return 0;
    if (key->sub_id < 0 || key->sub_id >= AREA_SUB_COUNT)
        return 0;
    return 1;
}
