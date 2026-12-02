// FUN_0206d188 - readable. matched: src/arm9/FUN_0206d188.c
/* Populate all five fields of an AreaKey and return the receiver pointer. */
#include <psz_field_ai.h>

AreaKey *AreaKey_Construct(AreaKey *key, u32 stage_id, u32 block_id, u32 variant_id, u32 sub_id, u32 room_id)
{
    key->stage_id = stage_id;
    key->block_id = block_id;
    key->variant_id = variant_id;
    key->sub_id = sub_id;
    key->room_id = room_id;
    return key;
}
