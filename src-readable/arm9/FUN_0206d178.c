// FUN_0206d178 - readable. matched: src/arm9/FUN_0206d178.c
/* Initialize all five fields of an AreaKey to the unset (-1) sentinel. */
#include <psz_field_ai.h>

void AreaKey_Ctor(AreaKey *key)
{
    key->stage_id = AREA_FIELD_INVALID;
    key->block_id = AREA_FIELD_INVALID;
    key->variant_id = AREA_FIELD_INVALID;
    key->sub_id = AREA_FIELD_INVALID;
    key->room_id = AREA_FIELD_INVALID;
}
