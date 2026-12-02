// FUN_0206d36c - readable. matched: src/arm9/FUN_0206d36c.c
/* Map a valid city hub AreaKey room (1..4) to its city variant index (0..3). */
#include <psz_field_ai.h>

int AreaKey_GetCityVariant(const AreaKey *key, s32 *out_variant)
{
    s32 variant;

    if (AreaKey_IsValid(key)) {
        s32 stage = key->stage_id;
        s32 block = key->block_id;
        int is_city = !(stage != AREA_STAGE_CITY || block != AREA_BLOCK_HUB);

        if (FIELD_IS_NONZERO(is_city)) {
            switch (key->room_id) {
            case 1:
                variant = 0;
                break;
            case 2:
                variant = 1;
                break;
            case 3:
                variant = 2;
                break;
            case 4:
                variant = 3;
                break;
            default:
                variant = AREA_CITY_VARIANT_INVALID;
                break;
            }
            if (out_variant)
                *out_variant = variant;
            return variant != AREA_CITY_VARIANT_INVALID;
        }
    }
    return 0;
}
